---
title: Latency, Throughput & Back-of-the-Envelope Estimation
slug: latency-throughput-estimation
order: 3
section: Fundamentals
summary: The numbers every engineer should know and a step-by-step method for estimating QPS, storage, bandwidth, and server count in minutes.
---

## What & Why

- **Latency** – time to complete one operation (ms). Users feel latency.
- **Throughput** – operations completed per unit time (requests/s, MB/s). Businesses pay for throughput.
- **Bandwidth** – the maximum possible throughput of a link.

They are related but different. A highway's **latency** is how long one car takes to cross it; its **throughput** is how many cars cross per hour. Adding lanes increases throughput without changing latency; raising the speed limit reduces latency.

**Little's Law** ties them together:

```text
Concurrency = Throughput × Latency
Example: 10,000 req/s × 0.2 s = 2,000 requests in flight at any moment
```

That tells you how many threads, connections, or workers you need.

## Percentiles, Not Averages

Averages hide pain. If 99 requests take 10 ms and 1 takes 2 s, the average is ~30 ms, but 1% of users wait 2 seconds. Use:

| Metric | Meaning |
|---|---|
| p50 (median) | Typical experience |
| p95 | Most users |
| p99 | Tail – often your most active users (they make the most requests) |
| p99.9 | Matters for fan-out: a page calling 100 services hits a p99 path on most loads |

**Tail-at-scale**: if one page fans out to 100 backends, each with p99 = 1 s, then `1 - 0.99^100 ≈ 63%` of page loads see at least one 1 s response.

## Latency Numbers Every Engineer Should Know

Approximate, order-of-magnitude values (modern hardware):

| Operation | Time | Relative |
|---|---|---|
| L1 cache reference | 1 ns | |
| Branch mispredict | 3 ns | |
| L2 cache reference | 4 ns | |
| Mutex lock/unlock | 17 ns | |
| Main memory reference | 100 ns | 100x L1 |
| Compress 1 KB (Snappy) | 2 µs | |
| Read 1 MB sequentially from memory | 3 µs | |
| Send 1 KB over 10 Gbps network | 1 µs | |
| SSD random read (4 KB) | 16-100 µs | |
| Read 1 MB sequentially from SSD | 50 µs | |
| Round trip within same datacenter | 500 µs | 0.5 ms |
| Read 1 MB sequentially from HDD | 1 ms | |
| HDD disk seek | 2-10 ms | |
| Round trip US East ↔ US West | 40-70 ms | |
| Round trip US ↔ Europe | 80-150 ms | |
| Round trip US ↔ Australia | 150-200 ms | |
| TLS handshake (new connection) | 1-2 RTTs extra | |

**Lessons**:

- Memory is ~100x faster than SSD random reads; SSD is ~100x faster than HDD seeks.
- A cross-continent round trip (~100 ms) costs as much as millions of memory reads. Avoid chatty cross-region calls.
- Sequential I/O is dramatically faster than random I/O – this is why Kafka and LSM trees use append-only logs.
- Compress before sending over the network.

## Handy Conversion Numbers

| Quantity | Value |
|---|---|
| Seconds per day | 86,400 ≈ **10^5** |
| Seconds per month | ~2.5 × 10^6 |
| Seconds per year | ~3 × 10^7 |
| 1 million requests/day | ≈ 12 req/s |
| 1 billion requests/day | ≈ 12,000 req/s |
| Peak factor | 2-3x average (social apps up to 5-10x) |

| Power of 2 | Approx | Name |
|---|---|---|
| 2^10 | 10^3 | KB |
| 2^20 | 10^6 | MB |
| 2^30 | 10^9 | GB |
| 2^40 | 10^12 | TB |
| 2^50 | 10^15 | PB |

| Data type | Size |
|---|---|
| char / ASCII | 1 B |
| int32 / int64 | 4 B / 8 B |
| UUID | 16 B (36 B as string) |
| Timestamp | 8 B |
| Typical tweet / short message | 100-300 B |
| Metadata row | 0.5-1 KB |
| Compressed photo | 200 KB - 2 MB |
| 1 min of 1080p video | ~ 50-100 MB |

## Availability Numbers

| Availability | Downtime / year | Downtime / month |
|---|---|---|
| 99% (two nines) | 3.65 days | 7.3 hours |
| 99.9% | 8.8 hours | 43.8 min |
| 99.99% | 52.6 min | 4.4 min |
| 99.999% | 5.3 min | 26 s |

Components in **series** multiply: two 99.9% services both required → 99.8%. Components in **parallel** (redundant) improve: two independent 99% replicas → `1 - 0.01^2 = 99.99%`.

## Typical Single-Server Capacities (rough)

| Component | Ballpark |
|---|---|
| Web/API server (simple JSON) | 1k-10k req/s per instance |
| PostgreSQL / MySQL (indexed point reads) | 10k-50k QPS; writes 1k-10k/s |
| Redis | 100k+ ops/s per node |
| Kafka broker | 100s of MB/s, ~1M msgs/s with batching |
| Cassandra node | 10k+ writes/s |
| 1 Gbps NIC | ~125 MB/s |

## Estimation Method (Step by Step)

1. **Users**: DAU (and MAU if needed).
2. **Actions per user per day**: reads and writes separately.
3. **QPS** = DAU × actions / 86,400. **Peak** = 2-3x.
4. **Storage per item** × items per day × retention (and × replication factor, usually 3).
5. **Bandwidth** = QPS × payload size (ingress for writes, egress for reads).
6. **Memory for cache** = 20% of daily read set (80/20 rule).
7. **Servers** = peak QPS / per-server capacity, then add headroom (×1.5-2).

## Worked Example: A Twitter-like Service

Assumptions: 200M DAU, each posts 2 tweets/day and reads 100 tweets/day. Tweet = 300 B text + 1 KB metadata; 10% of tweets have a 500 KB image.

```text
Writes: 200M × 2 = 400M tweets/day
        400M / 10^5 = 4,000 writes/s avg, ~12,000 peak

Reads:  200M × 100 = 20B tweet reads/day
        20B / 10^5 = 200,000 reads/s avg, ~600,000 peak
        Read:write ratio = 50:1  -> read-heavy, cache aggressively

Text storage: 400M × 1.3 KB ≈ 520 GB/day
              × 365 × 5 years ≈ 950 TB ≈ 1 PB  (× 3 replicas = 3 PB)

Media storage: 40M images × 500 KB = 20 TB/day  -> ~36 PB over 5 years
               -> object storage + CDN, not the database

Egress bandwidth (reads, text only): 200k/s × 1.3 KB ≈ 260 MB/s
Egress with media: dominated by images -> CDN essential

Cache: 20% of daily read set of distinct tweets, e.g. 20% × 520 GB ≈ 100 GB
       -> fits in a small Redis cluster (e.g. 4 × 32 GB nodes)

API servers: 600k peak QPS / 5k per server ≈ 120 servers (+ headroom -> ~180)
```

Write each line down in the interview. Precision does not matter; **orders of magnitude** do. The conclusions (read-heavy, media in object storage, CDN required, cache fits in memory) are what drive the design.

## Common Pitfalls

- Spending 15 minutes on arithmetic. Round aggressively (86,400 → 100,000).
- Forgetting peak vs average.
- Forgetting replication factor and indexes in storage.
- Mixing bits and bytes (1 Gbps = 125 MB/s).
- Producing numbers but never using them to justify a design decision.

## Interview Questions

**Q: What's the difference between latency and throughput? Can you improve one without the other?**
Latency is time per request; throughput is requests per time. Adding servers raises throughput without lowering latency; caching or moving closer to users lowers latency (and often raises throughput too).

**Q: Why do we care about p99 rather than average latency?**
Averages hide outliers. Heavy users hit the tail more often, and fan-out architectures amplify tail latency, so p99 dominates the perceived experience.

**Q: Estimate the QPS for 50M DAU, each doing 30 requests/day.**
50M × 30 = 1.5B/day ÷ 10^5 ≈ 15k QPS average; ~30-45k at peak.

**Q: How would you estimate how many app servers you need?**
Peak QPS ÷ measured per-server throughput (from load tests), then add 50-100% headroom for failures and spikes. Little's law helps size thread/connection pools.

## Key Takeaways

- Memory ≪ SSD ≪ network round trip across regions – design to minimize the slow operations.
- 1 day ≈ 10^5 seconds; 1M req/day ≈ 12 QPS.
- Estimate QPS, peak, storage (× replication), bandwidth, cache size, and server count.
- Use estimates to make decisions: read-heavy → cache; big blobs → object storage + CDN.
- Think in percentiles; tail latency grows with fan-out.
