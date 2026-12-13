---
title: Scalability – Vertical vs Horizontal
slug: scalability
order: 2
section: Fundamentals
summary: How systems grow to handle more load, the difference between scaling up and scaling out, and why statelessness is the key that unlocks horizontal scale.
---

## What & Why

**Scalability** is the ability of a system to handle more work by adding resources, ideally with performance growing roughly in proportion to the resources added.

A system can be *fast* but not *scalable* (a single tuned server that falls over at 2x load), or *scalable* but not *fast* (a large cluster where each request still takes 2 seconds). Performance is about one request; scalability is about many.

Analogy: a restaurant gets busier. It can either buy a bigger stove and hire a faster chef (**vertical**) or open more kitchens with more chefs working in parallel (**horizontal**). The first is simpler but has a ceiling; the second has no hard ceiling but requires coordination.

## Vertical Scaling (Scale Up)

Add more CPU, RAM, faster disks, or better network to a single machine.

| Pros | Cons |
|---|---|
| Zero code changes | Hard ceiling (largest cloud VMs ~ 400+ vCPU, ~ 24 TB RAM) |
| No distributed-systems complexity | Cost grows super-linearly at the high end |
| Strong consistency is trivial (one node) | Single point of failure |
| Great for databases early on | Upgrades often need downtime |

**When to use**: early-stage products, relational databases that are hard to shard, workloads that need large shared memory (in-memory analytics).

## Horizontal Scaling (Scale Out)

Add more machines and spread the load across them.

| Pros | Cons |
|---|---|
| Near-linear capacity growth | Requires load balancing, service discovery |
| Fault tolerance (lose one node, keep serving) | Data must be partitioned or replicated |
| Commodity hardware, elastic autoscaling | Consistency and coordination become hard |
| Rolling deploys with no downtime | Debugging and observability are harder |

```mermaid
flowchart TB
    subgraph Vertical
        V1["Server 4 CPU"] -->|"upgrade"| V2["Server 64 CPU"]
    end
    subgraph Horizontal
        LB["Load balancer"] --> H1["Server 4 CPU"]
        LB --> H2["Server 4 CPU"]
        LB --> H3["Server 4 CPU"]
        LB --> H4["Server 4 CPU"]
    end
```

## Statelessness: The Key to Scaling Out

A **stateless** service keeps no per-user data in local memory between requests. Any instance can serve any request, so you can add or remove instances freely.

Where does the state go?

- **Session data** → distributed cache (Redis) or signed tokens (JWT) carried by the client.
- **Uploaded files** → object storage (S3), not local disk.
- **Business data** → databases.

Bad (stateful):

```text
User logs in on server A → session stored in A's memory.
Next request routed to server B → "please log in again".
```

Workaround "sticky sessions" (always route a user to the same server) works but hurts load balance and failover. Prefer externalizing state.

## Scaling Each Tier

| Tier | How it scales | Typical limit / concern |
|---|---|---|
| Web / API servers | Horizontal behind a load balancer; autoscale on CPU or QPS | Easiest tier – keep it stateless |
| Cache | Cluster with consistent hashing (Redis Cluster, Memcached) | Hot keys, memory cost |
| Relational DB | Vertical first, then read replicas, then sharding | Writes go to one primary per shard |
| NoSQL DB | Built-in partitioning (Cassandra, DynamoDB) | Choosing a good partition key |
| Object storage | Practically unlimited (managed) | Cost, egress bandwidth |
| Async workers | Horizontal consumers on a queue | Queue partitions bound parallelism |

## The Scaling Journey of a Typical App

1. **1 server**: app + DB on one box. Fine for thousands of users.
2. **Separate DB**: app and DB on different machines, scaled independently.
3. **Load balancer + N app servers**: app made stateless.
4. **Cache**: Redis in front of DB for hot reads.
5. **Read replicas**: offload reads from the primary.
6. **CDN**: static assets and media served from the edge.
7. **Async processing**: queues for email, thumbnails, notifications.
8. **Sharding**: split the write load across multiple primary databases.
9. **Multi-region**: serve users from nearby data centres, survive region outages.

Each step solves the bottleneck exposed by the previous one. You should be able to explain *which metric* tells you it is time to move to the next step (CPU at 80%, replication lag, disk IOPS, p99 latency).

## Amdahl's Law and the Limits of Scaling

If a fraction `s` of the work is serial (cannot be parallelized), the maximum speedup with `N` machines is:

```text
Speedup(N) = 1 / (s + (1 - s) / N)
```

With `s = 5%`, even infinite machines give at most **20x**. In practice serial bottlenecks are: a single primary database, a global lock, a single coordinator, or a hot key. Good distributed design is largely about **removing serial points**.

## Autoscaling

- **Reactive**: scale on CPU > 70% or queue depth > threshold. Has a lag of minutes.
- **Scheduled**: scale up before known peaks (9 AM, Black Friday).
- **Predictive**: ML-based forecasting from historical traffic.

Always keep warm headroom; a new instance needs time to boot, warm caches, and pass health checks.

## Common Pitfalls

- Scaling the app tier while the database is the real bottleneck.
- Storing sessions or files on local disk, then adding a load balancer.
- Sharding too early, paying the complexity cost before it's needed.
- Ignoring cold-start time in autoscaling and getting overwhelmed during spikes.
- Assuming linear scaling when there is a shared serial resource.

## Interview Questions

**Q: When would you choose vertical over horizontal scaling?**
When the workload fits on one large machine with headroom, the component is hard to distribute (a relational DB with complex joins and transactions), and simplicity matters more than unbounded growth. Many companies run a single large Postgres primary for years.

**Q: What makes a service horizontally scalable?**
It is stateless (state externalized to DB/cache/object store), requests can be routed to any instance, and the downstream dependencies can also absorb the added load.

**Q: What is the downside of sticky sessions?**
Uneven load distribution, lost sessions when that server dies, and difficulty draining instances during deploys.

**Q: Your API servers are at 30% CPU but latency is high. What do you check?**
Downstream dependencies: database query latency, connection pool exhaustion, cache hit rate, lock contention, GC pauses, or network calls to third parties. Adding app servers would not help.

## Key Takeaways

- Vertical = bigger machine (simple, capped); horizontal = more machines (unbounded, complex).
- Statelessness is the prerequisite for horizontal scaling of application servers.
- Databases are usually the hardest tier to scale; use replicas for reads and sharding for writes.
- Serial bottlenecks (Amdahl's law) cap your speedup no matter how many machines you add.
- Scale step by step, guided by metrics, not by fashion.
