---
title: Replication & Partitioning (Sharding)
slug: replication-and-sharding
order: 10
section: Building Blocks
summary: How copying data (replication) gives availability and read scale, how splitting data (sharding) gives write scale, and the pitfalls of each.
---

## What & Why

- **Replication** = keeping copies of the *same* data on multiple machines. Goals: fault tolerance, read scaling, lower latency (copies near users).
- **Partitioning / sharding** = splitting data into *disjoint* subsets on different machines. Goal: scale storage and writes beyond one machine.

Real systems use both: each shard is replicated.

```mermaid
flowchart TB
    R["Router"] --> S1["Shard 1: users A-H"]
    R --> S2["Shard 2: users I-P"]
    R --> S3["Shard 3: users Q-Z"]
    S1 --> S1a[("Primary")]
    S1 --> S1b[("Replica")]
    S2 --> S2a[("Primary")]
    S2 --> S2b[("Replica")]
    S3 --> S3a[("Primary")]
    S3 --> S3b[("Replica")]
```

## Replication Topologies

### Single-Leader (Primary-Replica)

All writes go to the leader; the leader streams its log to followers; reads can go to followers.

| Pros | Cons |
|---|---|
| Simple, no write conflicts | Leader is the write bottleneck |
| Strong consistency if reading from leader | Failover is tricky (split brain, data loss with async) |
| Used by Postgres, MySQL, MongoDB | Replica reads can be stale |

### Multi-Leader

Multiple nodes (often one per region) accept writes and replicate to each other.

- Pros: local write latency in each region, survives region failure.
- Cons: **write conflicts** (two regions edit the same row) need resolution (LWW, merge, CRDT).
- Use: multi-region apps, offline-capable clients (each device is a "leader"), collaborative editing.

### Leaderless (Dynamo-style)

Clients write to several replicas directly; quorums (`W`, `R` out of `N`) decide success.

- Pros: no failover needed, highly available writes.
- Cons: eventual consistency, need **read repair** and **anti-entropy** (Merkle trees) to fix divergence.
- Used by Cassandra, DynamoDB, Riak.

## Synchronous vs Asynchronous Replication

| | Synchronous | Asynchronous | Semi-synchronous |
|---|---|---|---|
| Write ack after | All (or quorum of) replicas confirm | Leader writes locally | One replica confirms |
| Latency | Higher | Lowest | Medium |
| Data loss on leader crash | None | Recent writes may be lost | At most minimal |
| Availability | One slow replica blocks writes | High | Good |

**Replication lag**: async replicas may be seconds (or minutes under load) behind. This causes the read-your-writes and monotonic-read anomalies from the Consistency Models chapter.

## Failover

1. Detect leader failure (heartbeats time out, e.g., 10-30 s).
2. Elect a new leader (most up-to-date replica; via consensus like Raft or an external coordinator like ZooKeeper/etcd).
3. Reconfigure clients and other replicas.

Dangers: **split brain** (two leaders accept writes) → use fencing tokens / epochs; **lost writes** from async replication; false-positive detection during GC pauses or network blips.

## Partitioning Strategies

| Strategy | How | Pros | Cons |
|---|---|---|---|
| **Range** | Key ranges per shard (A-H, I-P...) or time ranges | Efficient range scans | Hot spots (all new timestamps hit the last shard) |
| **Hash** | `shard = hash(key) mod N` | Even distribution | Range scans hit every shard; resharding moves most keys |
| **Consistent hashing** | Hash ring with virtual nodes | Adding a node moves only ~1/N of keys | Slightly more complex |
| **Directory / lookup** | A service maps key → shard | Flexible, supports moving tenants | Lookup service is a dependency |
| **Geo** | By user region | Data residency, locality | Uneven region sizes |

### Choosing a Partition (Shard) Key

A good key:

- Has **high cardinality** (many distinct values).
- Distributes **load** evenly, not just data.
- Keeps data that's **queried together** on the same shard.

| System | Good shard key | Bad shard key |
|---|---|---|
| Chat messages | `conversation_id` | `timestamp` (hot shard) |
| Multi-tenant SaaS | `tenant_id` (with big-tenant handling) | `country` (low cardinality) |
| Social posts | `user_id` | `post_type` |
| Orders | `customer_id` or `order_id` | `status` |

Compound keys help: Cassandra `PRIMARY KEY ((conversation_id, month), message_ts)` bounds partition size.

## Problems Sharding Introduces

1. **Cross-shard queries** – "top 10 posts globally" needs scatter-gather across all shards.
2. **Cross-shard transactions** – require 2PC or sagas; avoid by co-locating related data.
3. **Hot shards** – a celebrity's shard is overloaded. Mitigate by splitting hot keys (`user_id#salt`), caching, or dedicated shards.
4. **Rebalancing** – adding shards means moving data. Approaches: fixed number of many small partitions (e.g., 1,024 logical partitions mapped onto fewer physical nodes), consistent hashing, or dynamic split/merge (Bigtable, HBase).
5. **Global secondary indexes** – index by a non-shard-key field needs either local indexes (scatter-gather reads) or a global index (async, cross-shard writes).
6. **Unique IDs** – auto-increment doesn't work across shards; use Snowflake IDs (timestamp + machine ID + sequence) or UUIDs.

### Snowflake ID Layout

```text
| 1 bit sign | 41 bits ms timestamp | 10 bits machine ID | 12 bits sequence |
-> 4096 IDs per ms per machine, roughly time-sortable, 64-bit
```

## When to Shard

Shard only when you must. Before sharding, try: query optimization and indexes, vertical scaling, read replicas, caching, archiving old data, splitting by feature (move the analytics tables to another DB). Sharding is a one-way door that complicates everything.

## Common Pitfalls

- Reading from async replicas right after a write.
- `hash mod N` sharding and then needing to add a shard (almost all keys move).
- Timestamp or auto-increment as shard key → write hot spot.
- Not planning for a "whale" tenant 1000x larger than average.
- Assuming failover is automatic and lossless.

## Interview Questions

**Q: What's the difference between replication and sharding?**
Replication copies the same data to multiple nodes (availability, read scale); sharding splits data across nodes (write and storage scale). Production systems shard and then replicate each shard.

**Q: How do you handle a hot partition?**
Identify the hot key; add a random suffix to spread writes and aggregate on read; cache reads; move the hot tenant to a dedicated shard; or rate limit.

**Q: What's the risk of asynchronous replication?**
If the leader fails, writes acknowledged but not yet replicated are lost; replica reads may be stale.

**Q: How would you shard a users table with 2 billion rows?**
Shard by `user_id` hash using many logical partitions (e.g., 4,096) mapped to physical nodes; a lookup for email → user_id uses a separate global index table sharded by email.

## Key Takeaways

- Replication = copies (availability, reads); sharding = splits (writes, storage).
- Single-leader is simplest; multi-leader and leaderless trade conflicts for availability.
- Async replication is fast but risks data loss and stale reads.
- Shard key choice is critical: high cardinality, even load, query locality.
- Shard as late as reasonably possible, and plan for rebalancing from day one.
