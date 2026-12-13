---
title: Caching
slug: caching
order: 8
section: Building Blocks
summary: Where to cache, read and write strategies (cache-aside, write-through, write-back), eviction policies like LRU and LFU, invalidation, and how to survive stampedes and hot keys.
---

## What & Why

A **cache** stores the results of expensive operations (DB queries, computations, remote calls) in fast storage, usually memory, so repeated requests are served quickly.

- Memory read: ~100 ns. SSD read: ~100 µs. DB query over network: ~1-10 ms.
- A cache with a 95% hit rate in front of a DB cuts DB load by 20x.

Analogy: keeping the 20 books you use most on your desk instead of walking to the library each time.

The two hard problems: **what to evict** when the cache is full, and **when to invalidate** stale data.

## Where Caches Live

| Layer | Example | What it caches |
|---|---|---|
| Client | Browser cache, mobile app storage | Static assets, API responses |
| CDN / edge | Cloudflare, CloudFront | Images, video, static pages |
| Load balancer / reverse proxy | Nginx, Varnish | Full HTTP responses |
| Application (in-process) | Guava, Caffeine, a HashMap | Config, hot small objects |
| Distributed cache | Redis, Memcached | Sessions, query results, computed views |
| Database | Buffer pool, query cache | Pages and index blocks |

In-process caches are fastest but each server has its own copy (inconsistency, duplicate memory). Distributed caches are shared but cost a network hop (~0.5 ms).

## Read & Write Strategies

### Cache-Aside (Lazy Loading) – most common

```mermaid
sequenceDiagram
    participant A as App
    participant C as Cache
    participant D as Database
    A->>C: GET user:42
    C-->>A: miss
    A->>D: SELECT * FROM users WHERE id = 42
    D-->>A: row
    A->>C: SET user:42 row EX 3600
```

On write: update the DB, then **delete** the cache key (not update – avoids races that leave stale data).

```text
function getUser(id):
    v = cache.get("user:" + id)
    if v != null: return v
    v = db.query(id)
    cache.set("user:" + id, v, ttl=3600)
    return v

function updateUser(id, data):
    db.update(id, data)
    cache.delete("user:" + id)
```

### Read-Through

The cache itself loads from the DB on a miss (the app only talks to the cache). Same behaviour, cleaner app code, requires a cache that supports loaders.

### Write-Through

Writes go to cache and DB synchronously. Cache is always fresh, but every write pays both latencies and the cache fills with data that may never be read.

### Write-Back (Write-Behind)

Writes go to the cache only; the cache flushes to DB asynchronously in batches. Very fast writes, but data loss if the cache node dies before flushing. Used for counters, metrics, and in CPU caches.

### Write-Around

Writes go straight to DB; cache is populated only on reads. Good when written data is rarely re-read soon (logs, bulk imports).

| Strategy | Read latency | Write latency | Consistency | Risk |
|---|---|---|---|---|
| Cache-aside | Miss penalty on first read | DB only | Good with delete-on-write | Stale on race; stampede |
| Read-through | Same | DB only | Same | Cache becomes critical dependency |
| Write-through | Always warm | Cache + DB | Strong | Wasted memory |
| Write-back | Always warm | Very low | Weak until flush | Data loss |
| Write-around | Miss after write | DB only | Good | Recent writes miss cache |

## Eviction Policies

| Policy | Evicts | Good for |
|---|---|---|
| **LRU** (least recently used) | Item untouched for longest | General purpose, recency-heavy workloads |
| **LFU** (least frequently used) | Item with fewest hits | Stable popularity (top products) |
| **FIFO** | Oldest inserted | Simple; rarely optimal |
| **TTL-based** | Expired items | Data with natural freshness bounds |
| **Random** | Random item | Cheap approximation (Redis uses sampled LRU) |
| **W-TinyLFU** | Frequency sketch + admission window | Modern best (Caffeine) |

LRU is implemented with a **hash map + doubly linked list** for O(1) get/put – a classic interview problem (LeetCode 146) that connects DSA to system design.

## Cache Invalidation

> "There are only two hard things in computer science: cache invalidation and naming things."

Approaches:

1. **TTL** – simplest; accept up to TTL seconds of staleness. Add random jitter (e.g., 3600 ± 300 s) so keys don't expire together.
2. **Explicit delete on write** – cache-aside pattern.
3. **Event-driven** – DB change data capture (CDC, e.g. Debezium) publishes changes to Kafka; a consumer invalidates keys. Works across services.
4. **Versioned keys** – `product:42:v7`; bump the version on change and old keys age out.

### The Classic Race

```text
T1: read miss, reads DB (old value)
T2: updates DB, deletes cache
T1: writes old value into cache   <- stale until TTL
```

Mitigations: short TTLs, delayed double delete (delete again ~1 s after write), or versioned writes (only set if version is newer).

## Failure Modes and Fixes

| Problem | What happens | Fix |
|---|---|---|
| **Cache stampede / thundering herd** | Hot key expires; 10k requests hit DB at once | Request coalescing (single-flight lock), early probabilistic refresh, stale-while-revalidate |
| **Cache penetration** | Requests for keys that don't exist always miss and hit DB | Cache negative results (short TTL), Bloom filter of valid keys |
| **Cache avalanche** | Many keys expire at the same time or cache cluster restarts | TTL jitter, warm-up, multi-level caches, DB rate limiting |
| **Hot key** | One key (celebrity profile) overloads one cache node | Replicate hot keys across nodes (`key#1..key#N`), local in-process cache |
| **Big key** | 10 MB value blocks a Redis thread | Split values, compress, store in object storage |

## Sizing a Cache

Use the 80/20 rule: 20% of items get 80% of traffic.

```text
Daily distinct items read: 50M products × 2 KB = 100 GB
Cache 20% hottest: ~20 GB  -> a 3-node Redis cluster with replicas
Expected hit rate: measure! Aim for > 90% on hot paths.
```

## Redis vs Memcached

| | Redis | Memcached |
|---|---|---|
| Data types | Strings, hashes, lists, sets, sorted sets, streams | Strings only |
| Persistence | RDB snapshots, AOF | None |
| Replication / clustering | Built in | Client-side sharding |
| Threading | Mostly single-threaded command execution | Multi-threaded |
| Use cases | Leaderboards, rate limiting, queues, sessions | Simple, large, volatile caches |

## Common Pitfalls

- Caching without a plan for invalidation.
- Updating instead of deleting the cache entry on write (race conditions).
- Same TTL for every key (avalanche).
- Treating the cache as the source of truth (unless using write-back deliberately).
- Not monitoring hit rate, evictions, and memory.

## Interview Questions

**Q: Cache-aside vs write-through – which would you pick for a user profile service?**
Cache-aside: profiles are read far more than written, and on update we delete the key. Write-through would warm the cache on every write, which wastes memory for rarely-viewed profiles.

**Q: How do you prevent a cache stampede on a hot key?**
Use a per-key lock so only one request recomputes while others wait or serve the stale value; refresh popular keys before expiry; add TTL jitter.

**Q: How would you implement an LRU cache?**
A hash map from key to node in a doubly linked list ordered by recency. Get: move node to front. Put: insert at front; if over capacity, remove the tail. Both O(1).

**Q: How do you keep a cache consistent with the DB across multiple services?**
Publish change events (CDC from the DB log or outbox events) and have consumers invalidate affected keys; combine with TTLs as a safety net.

## Key Takeaways

- Cache at every layer where it pays off: client, CDN, proxy, app, distributed cache.
- Cache-aside with delete-on-write is the default pattern.
- LRU (hash map + doubly linked list) is the default eviction; LFU suits stable popularity.
- Use TTL jitter, request coalescing, negative caching, and hot-key replication to avoid failure modes.
- Invalidation strategy must be part of the design, not an afterthought.
