---
title: DNS & CDN
slug: dns-and-cdn
order: 6
section: Building Blocks
summary: How a domain name becomes an IP address, how DNS is used for traffic steering, and how CDNs cache content at the edge to cut latency and origin load.
---

## What & Why

Before a single byte of your application runs, the client must find your servers (**DNS**) and ideally fetch heavy content from somewhere nearby (**CDN**). These two layers handle the first and often the largest share of traffic for any web product.

## DNS: The Internet's Phone Book

DNS maps human-friendly names (`api.example.com`) to IP addresses (`203.0.113.10`). It is a hierarchical, distributed, heavily cached, eventually consistent (AP) database.

```mermaid
sequenceDiagram
    participant B as Browser
    participant R as Recursive resolver
    participant Root as Root server
    participant TLD as TLD server for com
    participant Auth as Authoritative NS
    B->>R: api.example.com?
    R->>Root: api.example.com?
    Root-->>R: ask .com TLD
    R->>TLD: api.example.com?
    TLD-->>R: ask ns1.example.com
    R->>Auth: api.example.com?
    Auth-->>R: A 203.0.113.10, TTL 300
    R-->>B: 203.0.113.10
```

Caching happens at every level: browser, OS, recursive resolver (ISP or 8.8.8.8). The **TTL** controls how long a record may be cached.

### Common Record Types

| Record | Purpose | Example |
|---|---|---|
| A / AAAA | Name → IPv4 / IPv6 | `api.example.com A 203.0.113.10` |
| CNAME | Alias to another name | `www → example.cdn-provider.net` |
| NS | Delegates a zone to name servers | `example.com NS ns1.example.com` |
| MX | Mail servers | `example.com MX 10 mail.example.com` |
| TXT | Arbitrary text (SPF, domain verification) | `v=spf1 include:...` |
| SRV | Service location with port | Used by service discovery |

### TTL Trade-off

| Short TTL (30-60 s) | Long TTL (hours) |
|---|---|
| Fast failover and traffic shifts | Fewer DNS lookups, lower latency |
| More resolver queries, higher cost | Changes propagate slowly |

Tip: lower the TTL a day **before** a planned migration, then switch, then raise it again.

### DNS-Based Traffic Steering

- **Round-robin DNS** – return multiple A records; clients pick one. Crude, no health awareness.
- **Geo DNS** – return the IP of the nearest region based on resolver location.
- **Latency-based routing** – return the region with lowest measured latency (e.g., Route 53).
- **Weighted routing** – send 5% of traffic to a canary region.
- **Failover routing** – health checks remove unhealthy endpoints.
- **Anycast** – the same IP is announced from many locations via BGP; the network routes to the nearest. Used by DNS root servers, Cloudflare, Google public DNS.

Limitation: clients and resolvers may ignore TTLs and cache longer, so DNS failover is never instant.

## CDN: Content Delivery Network

A CDN is a globally distributed network of **edge servers (PoPs)** that cache content close to users.

```mermaid
flowchart LR
    U1["User in Mumbai"] --> E1["Edge PoP Mumbai"]
    U2["User in Paris"] --> E2["Edge PoP Paris"]
    U3["User in Ohio"] --> E3["Edge PoP Chicago"]
    E1 -->|"cache miss"| S["Origin shield"]
    E2 -->|"cache miss"| S
    E3 -->|"cache miss"| S
    S -->|"miss"| O["Origin: object storage or app servers"]
```

### Why Use a CDN

- **Latency**: Mumbai user gets a 10 ms response instead of 250 ms from a US origin.
- **Offload**: 90-99% of static traffic never hits the origin.
- **Bandwidth cost**: CDN egress is often cheaper than cloud origin egress.
- **Resilience**: absorbs DDoS traffic, serves stale content if origin is down.
- **TLS termination** near users reduces handshake latency.

### What to Put on a CDN

| Content | CDN-friendly? | Notes |
|---|---|---|
| JS, CSS, fonts, images | Yes | Use content-hashed filenames, cache for 1 year |
| Video segments (HLS/DASH) | Yes | The main use case for streaming platforms |
| Public API responses (product catalog) | Sometimes | Short TTL, vary by headers carefully |
| Personalized pages, auth'd APIs | Rarely | Can use edge compute, but cache keys get complex |

### Push vs Pull CDN

| Pull CDN | Push CDN |
|---|---|
| Edge fetches from origin on first miss | You upload content to the CDN ahead of time |
| Simple, self-populating | Full control over what's cached |
| First request per edge is slow | Good for large, predictable files (game patches, video) |
| Most common for web | More operational work |

### Cache Control and Invalidation

Origin sets HTTP headers:

```text
Cache-Control: public, max-age=31536000, immutable      # hashed static assets
Cache-Control: public, max-age=60, stale-while-revalidate=30   # semi-dynamic
Cache-Control: private, no-store                          # user-specific data
```

To update content:

1. **Versioned URLs** (best): `app.3f9a1c.js`. New deploy → new URL → no invalidation needed.
2. **Purge API**: explicitly invalidate a path (takes seconds to minutes globally).
3. **Short TTLs**: trade freshness for origin load.

### Origin Shield

A middle cache tier between edges and origin. Without it, 200 edge PoPs missing at once means 200 origin requests for the same object. With a shield, the origin sees one.

## Putting It Together: Request Path

1. User types `www.example.com`.
2. DNS returns a CNAME to the CDN; CDN's DNS returns the nearest edge IP (geo / anycast).
3. Browser opens TLS to the edge.
4. Static assets: served from edge cache.
5. API calls (`api.example.com`): DNS latency-based routing sends the user to the nearest region's load balancer.

## Common Pitfalls

- Long DNS TTLs blocking an emergency failover.
- Caching personalized responses publicly (leaking one user's data to another).
- Forgetting `Vary` headers (e.g., serving gzip to a client that can't decode it).
- Not versioning assets and then needing a global purge on every deploy.
- Ignoring cache hit ratio monitoring; a misconfigured cache key can drop hit ratio to near zero.

## Interview Questions

**Q: What happens when you type a URL into the browser?**
DNS resolution (browser/OS cache → recursive resolver → root → TLD → authoritative), TCP + TLS handshake, HTTP request (possibly to a CDN edge), load balancer, app server, response, rendering, and fetching of sub-resources (often from CDN).

**Q: How does a CDN decide which edge serves a user?**
Usually via DNS (geo/latency-based answers) or anycast routing, where the same IP is announced from many PoPs and BGP delivers packets to the nearest one.

**Q: How do you deploy a new version of your JS bundle without users getting stale files?**
Content-hash the filename, set a 1-year immutable cache on it, and serve `index.html` with a short or no cache. The new HTML references the new hashed file.

**Q: Why is DNS-based failover slow?**
Resolvers and clients cache records for the TTL (and sometimes longer). Until caches expire, some clients still go to the old IP.

## Key Takeaways

- DNS is a hierarchical, cached, eventually consistent lookup system; TTL is the freshness vs load knob.
- DNS can steer traffic by geography, latency, weight, or health.
- CDNs cache content at the edge for lower latency, lower origin load, and DDoS protection.
- Prefer versioned URLs over purges; use origin shields to protect the origin.
- Never publicly cache personalized responses.
