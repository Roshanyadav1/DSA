---
title: Design a Distributed Key-Value Store
slug: design-distributed-key-value-store
order: 22
section: Case Studies
summary: A Dynamo-style highly available key-value store combining consistent hashing, replication, tunable quorums, vector clocks, hinted handoff, Merkle-tree anti-entropy, gossip, and an LSM storage engine.
---

## Problem

Design a distributed key-value store (in the spirit of Dynamo / Cassandra / Riak) supporting `put(key, value)` and `get(key)` across hundreds of nodes, staying available through node and network failures.

This question ties together almost every building block in this guide.

## Requirements

### Functional

1. `put(key, value)` and `get(key)`; `delete(key)`.
2. Values up to ~1 MB; keys up to 256 B.
3. Optional TTL per key.
4. Tunable consistency per request.

### Non-Functional

| Requirement | Target |
|---|---|
| Availability | Always writable (AP by default) |
| Latency | p99 < 10 ms within a region |
| Scale | Petabytes; millions of ops/s; add nodes without downtime |
| Durability | No acknowledged write lost if fewer than N nodes fail |
| Consistency | Eventual by default; strong-ish via quorum |
| Operations | Decentralized – no single master |

## Capacity Estimation

```text
Data: 10B keys × 10 KB avg = 100 TB; × replication factor 3 = 300 TB
Node: 4 TB usable SSD at ~60% fill target ≈ 2.4 TB -> 300 / 2.4 ≈ 125 nodes

Traffic: 2M ops/s (70% reads)
  per node ≈ 2M × (RF-weighted) / 125 ≈ 16k-50k ops/s -> fine for SSD + LSM

Memory: Bloom filters ~10 bits/key -> 10B × 3 replicas × 10 bits ≈ 37.5 GB cluster-wide (fine)
```

## API

```text
put(key, value, context?, consistency = QUORUM) -> ok
get(key, consistency = QUORUM) -> [ (value, context) ]     # may return siblings
delete(key, context) -> ok                                  # writes a tombstone

HTTP form:
  PUT    /kv/{key}   headers: X-Consistency: ONE|QUORUM|ALL, X-Context: <vector clock>
  GET    /kv/{key}
  DELETE /kv/{key}
```

`context` carries the version (vector clock) so writes can supersede what the client read.

## Data Model

Internally each record:

```text
key         bytes
value       bytes
version     vector clock { nodeA: 3, nodeB: 1 }
timestamp   for LWW tie-breaks and TTL
tombstone   bool (deletes)
ttl         optional
```

## High-Level Design

```mermaid
flowchart TB
    C["Client"] --> CO["Coordinator node - any node"]
    CO --> N1["Replica node 1"]
    CO --> N2["Replica node 2"]
    CO --> N3["Replica node 3"]
    subgraph NodeInternals["Inside each node"]
        RPC["Request handler"] --> SE["Storage engine - LSM"]
        SE --> MEM["Memtable and WAL"]
        SE --> SST[("SSTables with Bloom filters")]
        RPC --> GOS["Gossip and failure detector"]
        RPC --> AE["Anti-entropy - Merkle trees"]
    end
```

Every node is identical (no master). Any node can act as the **coordinator** for a request; clients may route directly to a replica using a token-aware driver.

## Deep Dive 1: Partitioning with Consistent Hashing

- Keys hashed (e.g., Murmur3) onto a ring; each physical node owns many **virtual nodes** (e.g., 256).
- The key's **preference list** = next N distinct physical nodes clockwise (N = 3), ideally spread across racks/AZs.
- Adding a node: it takes ownership of small slices from many nodes; data streamed in the background.

## Deep Dive 2: Replication and Quorums

```mermaid
sequenceDiagram
    participant C as Client
    participant CO as Coordinator
    participant A as Replica A
    participant B as Replica B
    participant D as Replica C
    C->>CO: put k, v, W = 2
    CO->>A: write
    CO->>B: write
    CO->>D: write
    A-->>CO: ack
    B-->>CO: ack
    CO-->>C: OK, W reached
    D-->>CO: ack, late
```

| Setting | N=3 example | Behaviour |
|---|---|---|
| W=1, R=1 | Fastest | Eventual; may read stale |
| W=2, R=2 | R+W > N | Reads see latest acknowledged write (unless concurrent/sloppy) |
| W=3, R=1 | Read-optimized | Writes fail if any replica down |
| W=1, R=3 | Write-optimized | Slow reads |

## Deep Dive 3: Versioning and Conflict Resolution

Concurrent writes to the same key on different replicas (e.g., during a partition) create divergent versions.

**Vector clocks**: each version carries `{node: counter}`. Version X **descends** from Y if every counter in X ≥ Y. If neither descends from the other, they're **concurrent** → both kept as siblings.

```text
v1 = {A:1}             write via A
v2 = {A:2}             update via A           (v2 descends v1 -> replace)
v3 = {A:2, B:1}        update via B from v2
v4 = {A:3}             concurrent update via A from v2
v3 vs v4: neither descends -> conflict -> return both to client
client merges -> writes v5 = {A:3, B:1} (+ increments its coordinator's counter)
```

Simpler alternative: **last-write-wins** by timestamp (Cassandra default) – easy, but silently drops concurrent writes and relies on synchronized clocks. CRDTs are a middle ground for counters and sets.

## Deep Dive 4: Handling Failures

| Failure | Technique | How it works |
|---|---|---|
| Temporary node failure | **Sloppy quorum + hinted handoff** | Write goes to the next healthy node with a "hint" (intended owner); delivered when owner recovers |
| Replica divergence | **Read repair** | On read, coordinator compares versions from R replicas; pushes newest to stale ones |
| Long-term divergence | **Anti-entropy with Merkle trees** | Replicas compare hash trees of key ranges; only mismatched subtrees are synced – O(log n) comparisons |
| Node membership / failure detection | **Gossip protocol** | Each node periodically exchanges heartbeat tables with random peers; failure suspected if heartbeat stale (phi accrual detector) |
| Permanent node loss | Re-replication | Ring ownership reassigned; data streamed from remaining replicas |
| Datacenter loss | Multi-DC replication | e.g. 3 replicas per DC, LOCAL_QUORUM for latency |

**Merkle tree**: leaves are hashes of key ranges; each parent is the hash of its children. If root hashes match, replicas are in sync. Otherwise descend only into differing children.

```text
          root H(H12, H34)
         /                \
     H12 = H(H1,H2)    H34 = H(H3,H4)
     /     \            /      \
   H1      H2         H3       H4     <- hash of each key range
If H34 differs but H12 matches, only ranges 3 and 4 are compared further.
```

## Deep Dive 5: Storage Engine (LSM Tree)

Write path:

1. Append to **commit log / WAL** (sequential, durable).
2. Insert into **memtable** (sorted in-memory structure, e.g., skip list).
3. When memtable is full, flush to an immutable **SSTable** on disk.

Read path:

1. Check memtable.
2. Check SSTables newest → oldest; **Bloom filter** per SSTable skips files that definitely don't contain the key; sparse index locates the block.
3. Merge versions; return newest (or siblings).

**Compaction** merges SSTables, drops overwritten values and expired tombstones. Strategies: size-tiered (write-friendly) vs leveled (read-friendly).

**Deletes** write tombstones (not immediate removal) so deletions propagate to replicas; tombstones are purged after a grace period longer than the repair interval (otherwise deleted data "resurrects").

## Bottlenecks and Scaling

| Concern | Mitigation |
|---|---|
| Hot keys | Client-side caching, key splitting, request coalescing |
| Large partitions / values | Value size limits; chunk large values; store blobs elsewhere |
| Compaction I/O spikes | Throttle compaction; leveled vs size-tiered tuning |
| Tombstone buildup | TTL design, grace period tuning, regular repair |
| Cross-DC latency | LOCAL_QUORUM; async cross-DC replication |
| Clock skew (LWW) | NTP, hybrid logical clocks, or vector clocks |

## Trade-offs

| Decision | Option A | Option B | Choice |
|---|---|---|---|
| CAP stance | CP: consensus per key range (Raft) | AP: quorums + reconciliation | AP for this design (always writable) |
| Conflict resolution | LWW: simple | Vector clocks: no silent loss | Vector clocks, LWW option per table |
| Membership | Central coordinator (ZooKeeper) | Gossip | Gossip (no SPOF) |
| Storage engine | B-tree: fast reads | LSM: fast writes | LSM |
| Quorum | Strict | Sloppy + hinted handoff | Sloppy for availability |

Contrast: a **CP** KV store (etcd, Spanner-style, TiKV) uses Raft groups per range; writes need a majority leader; unavailable for minority partitions but linearizable.

## Interview Questions

**Q: How does the system stay writable when a replica is down?**
Sloppy quorum: the coordinator writes to the next healthy node with a hint; hinted handoff delivers it to the real owner when it returns.

**Q: How do replicas detect and fix divergence efficiently?**
Read repair during reads, plus periodic anti-entropy using Merkle trees so only differing key ranges are exchanged.

**Q: What are vector clocks and why use them?**
Per-node counters attached to each version that capture causality; they distinguish "newer" from "concurrent" updates so conflicts are detected instead of silently overwritten.

**Q: Why an LSM-tree?**
Writes become sequential appends (WAL + memtable flush), giving high write throughput; Bloom filters and compaction keep reads acceptable.

**Q: With N=3, which R and W would you choose?**
R=2, W=2 for balanced strong-ish consistency that tolerates one node failure; or W=1/R=1 for latency when staleness is acceptable.

## Key Takeaways

- Consistent hashing with vnodes for partitioning; preference lists for replication.
- Tunable quorums (R + W > N) trade latency for consistency per request.
- Vector clocks detect concurrent writes; LWW is simpler but lossy.
- Hinted handoff, read repair, Merkle-tree anti-entropy, and gossip keep the system available and convergent.
- LSM storage + Bloom filters + compaction give high write throughput.
