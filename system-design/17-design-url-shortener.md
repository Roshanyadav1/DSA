---
title: Design a URL Shortener
slug: design-url-shortener
order: 17
section: Case Studies
summary: A read-heavy service that maps short codes to long URLs, covering ID generation, base62 encoding, caching, redirects, and analytics at billions of redirects per month.
---

## Problem

Build a service like a typical link shortener: given a long URL, return a short one (`https://sho.rt/aZ3x9Q`). Visiting the short URL redirects to the original.

## Requirements

### Functional

1. Create a short URL from a long URL (optionally a custom alias and expiry).
2. Redirect a short URL to the original.
3. Basic click analytics (count, referrer, country).
4. Links can expire; users can delete their links.

### Non-Functional

| Requirement | Target |
|---|---|
| Read latency (redirect) | p99 < 50 ms |
| Availability | 99.99% for redirects (broken links are very visible) |
| Scale | 100M new URLs/month, 100:1 read:write |
| Durability | Links must never be lost before expiry |
| Unpredictability | Codes should not be trivially enumerable |
| Consistency | Eventual is fine for analytics; a new link should work within ~1 s |

## Capacity Estimation

```text
Writes: 100M / month ≈ 100M / (2.5 × 10^6 s) ≈ 40 URLs/s (peak ~ 100/s)
Reads:  100 × writes = 4,000 redirects/s (peak ~ 10-20k/s)

Storage per record: short code 7 B + long URL ~ 200 B + metadata ~ 100 B ≈ 500 B
5 years: 100M × 12 × 5 = 6B records × 500 B = 3 TB (× 3 replicas ≈ 9 TB)

Code length: base62 (a-z, A-Z, 0-9)
  62^6 ≈ 56.8 billion, 62^7 ≈ 3.5 trillion -> 7 chars is plenty for 6B links

Cache: 20% of daily reads' distinct URLs
  daily reads = 4,000 × 10^5 = 400M; assume 20% hot -> ~80M × 500 B ≈ 40 GB
  -> fits in a small Redis cluster

Analytics events: 4k/s × ~200 B ≈ 0.8 MB/s -> trivial for Kafka
```

Conclusion: modest write volume, high read volume, small data. Optimize reads with caching; writes are easy.

## API

```text
POST /v1/urls
  body: { "long_url": "https://...", "custom_alias": "summer-sale", "expires_at": "2027-01-01" }
  -> 201 { "short_url": "https://sho.rt/aZ3x9Q", "code": "aZ3x9Q" }

GET /{code}
  -> 301 or 302 Location: https://original...      (404 if missing, 410 if expired)

GET /v1/urls/{code}/stats?from=...&to=...
  -> { "clicks": 1203, "by_country": {...}, "by_day": [...] }

DELETE /v1/urls/{code}
  -> 204
```

**301 vs 302**: 301 (permanent) lets browsers cache the redirect → less load but you lose click analytics for repeat visits. 302 (temporary) hits your server every time → accurate analytics. Most shorteners use 302 (or 301 with short `Cache-Control`).

## Data Model

```text
Table urls
  code         VARCHAR(10)  PRIMARY KEY
  long_url     TEXT
  user_id      BIGINT
  created_at   TIMESTAMP
  expires_at   TIMESTAMP NULL

Table users
  user_id, email, plan, created_at

Analytics (OLAP store, e.g. ClickHouse)
  code, ts, country, referrer, device
```

Access pattern is a pure key lookup by `code` → a key-value store (DynamoDB, Cassandra) or a sharded relational DB both work. 3 TB is small; even a sharded PostgreSQL works.

## High-Level Design

```mermaid
flowchart LR
    U["Users"] --> CDN["CDN or edge"]
    CDN --> LB["Load balancer"]
    LB --> W["Write service"]
    LB --> R["Redirect service"]
    W --> IDG["ID generator - counter ranges"]
    W --> DB[("URL store - KV or sharded SQL")]
    R --> C[("Redis cache")]
    R --> DB
    R --> K["Kafka click events"]
    K --> AN["Analytics consumers"]
    AN --> OL[("OLAP store")]
```

**Write path**: validate URL → get unique ID → base62-encode → store → return.
**Read path**: check cache → on miss read DB, populate cache → emit click event asynchronously → 302 redirect.

## Deep Dive 1: Generating Short Codes

| Approach | How | Pros | Cons |
|---|---|---|---|
| **Hash + truncate** | `base62(md5(long_url))[:7]` | Same URL → same code (dedupe) | Collisions → must check DB and retry with salt |
| **Random code** | 7 random base62 chars | Unpredictable | Collision check needed; rises as space fills |
| **Global counter + base62** | ID 125 → "21" | No collisions, short | Single counter is a bottleneck; codes are sequential/guessable |
| **Counter ranges (ticket server)** | Each write server leases ranges of 10k IDs from ZooKeeper/DB | No collisions, no per-write coordination | Lost range on crash (harmless gaps) |
| **Snowflake-style IDs** | timestamp + machine + seq | Decentralized | 64-bit → 11 base62 chars; longer codes |
| **Pre-generated key service** | Offline job fills a table of unused codes; servers pop batches | Fast, random-looking | Extra service and storage |

**Recommended**: counter ranges + base62, with a bijective shuffle (e.g., multiply by a large prime mod 62^7, or a small Feistel cipher) so codes look random and are not enumerable.

Base62 encoding:

```cpp
string toBase62(uint64_t n) {
    const string alphabet = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    if (n == 0) return "0";
    string s;
    while (n > 0) { s += alphabet[n % 62]; n /= 62; }   // repeated division, like base conversion
    reverse(s.begin(), s.end());
    return s;
}
// 125 -> "21" because 125 = 2 × 62 + 1
```

**Custom aliases**: insert with a conditional write (`INSERT ... IF NOT EXISTS`); return 409 if taken. Reserve a namespace so aliases never collide with generated codes (e.g., generated codes are exactly 7 chars; aliases must be ≥ 8 or contain `-`).

## Deep Dive 2: Fast Redirects

- **Cache-aside** in Redis with LRU eviction; hot links (viral tweets) are always in cache. Expected hit ratio > 90%.
- **In-process LRU** on each redirect server for the very hottest codes (removes even the Redis hop).
- **Negative caching** for nonexistent codes (bots probe random codes) + a Bloom filter of existing codes.
- **Edge**: serve redirects for the top links at CDN edges with short TTL.
- Redirect service is stateless; scale horizontally.

## Deep Dive 3: Analytics Without Slowing Redirects

The redirect handler must never wait on analytics. It writes a click event to a local buffer → Kafka (async, fire-and-forget with retries). Stream consumers aggregate per minute and write to an OLAP store. Counts are eventually consistent (seconds).

## Deep Dive 4: Expiry and Cleanup

- Check `expires_at` on read (return 410).
- Use DB TTL features (DynamoDB TTL, Cassandra TTL) or a nightly batch job to delete expired rows.
- Optionally recycle codes after a quarantine period (usually not worth the risk).

## Bottlenecks and Scaling

| Concern | Mitigation |
|---|---|
| Viral link → hot key | In-process cache + Redis replicas; CDN edge caching |
| ID generator failure | Range leasing; servers hold a buffer of IDs; multiple ticket servers with odd/even ranges |
| DB growth | Shard by `code` (hash); 3 TB fits comfortably across a few shards |
| Abuse (phishing, spam) | URL reputation checks (Safe Browsing), rate limiting per user/IP, CAPTCHAs |
| Region outage | Multi-region read replicas; redirects can be served from any region |

## Trade-offs

| Decision | Option A | Option B | Choice |
|---|---|---|---|
| Redirect code | 301: cacheable, less load | 302: accurate analytics | 302 with short cache headers |
| Code generation | Hashing: dedupes | Counter ranges: no collisions | Counter ranges + shuffle |
| Database | SQL: familiar, constraints | KV/NoSQL: simple scale-out | Either; KV fits the access pattern |
| Analytics | Sync DB increment: exact | Async stream: fast redirects | Async |
| Same long URL twice | Return existing code (needs index on long_url) | New code each time | New code per user; optional dedupe per user |

## Interview Questions

**Q: How long should the short code be?**
With base62, 7 characters give ~3.5 trillion combinations, enough for billions of URLs over many years with room to spare.

**Q: How do you avoid two servers generating the same code?**
Use a centralized range allocator (each server leases a block of IDs) or a Snowflake-style generator with unique machine IDs, so uniqueness doesn't depend on checking the DB.

**Q: How do you stop people from enumerating all links?**
Don't expose sequential IDs: permute the counter with a reversible bijection or encrypt it before base62 encoding; rate limit lookups; optionally use longer codes for private links.

**Q: 301 or 302?**
302 if you need analytics on every click; 301 if you want minimal load and don't care about repeat-click analytics.

**Q: What happens when a link goes viral?**
Its code is served from in-process caches and Redis, possibly from the CDN edge; the DB sees almost no extra load. Click events are buffered asynchronously.

## Key Takeaways

- Extremely read-heavy: design around a cache-first redirect path.
- 7 base62 characters cover trillions of URLs.
- Prefer collision-free ID generation (counter ranges) over hashing, and obfuscate to prevent enumeration.
- Keep analytics asynchronous via a stream.
- Handle abuse, expiry, and hot links explicitly.
