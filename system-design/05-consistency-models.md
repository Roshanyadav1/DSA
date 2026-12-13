---
title: Consistency Models
slug: consistency-models
order: 5
section: Fundamentals
summary: The spectrum from linearizability to eventual consistency, session guarantees like read-your-writes, and how conflicts are resolved.
---

## What & Why

A **consistency model** is a contract between a data store and its clients: *"if you do these writes, here is what reads may return."* Stronger models are easier to program against but cost latency and availability. Weaker models are fast and available but push complexity to the application.

Analogy: a shared Google Doc where everyone sees every keystroke instantly is strong consistency. Emailing copies of a document around and merging changes later is eventual consistency.

## The Spectrum

```mermaid
flowchart LR
    L["Linearizable"] --> S["Sequential"]
    S --> C["Causal"]
    C --> SS["Session guarantees"]
    SS --> E["Eventual"]
```

Left = strongest, slowest. Right = weakest, fastest.

| Model | Guarantee | Example systems |
|---|---|---|
| **Linearizable (strong)** | Every operation appears to take effect instantly at one point between its start and end; all clients see the same order, consistent with real time | Spanner, etcd, ZooKeeper writes, single-leader DB reading from leader |
| **Sequential** | All clients see operations in the same order, and each client's ops in program order, but not necessarily real-time order | Some cache coherence protocols |
| **Causal** | Operations that are causally related (A caused B) are seen in that order by everyone; concurrent ops may be seen in different orders | COPS, MongoDB causal sessions |
| **Read-your-writes** | A client always sees its own previous writes | Session-sticky reads, DynamoDB consistent read |
| **Monotonic reads** | A client never sees data go "back in time" | Pinning a user to one replica |
| **Monotonic writes** | A client's writes are applied in order | Most single-leader systems |
| **Eventual** | If writes stop, all replicas eventually converge | DNS, Cassandra ONE, S3 (historically for overwrites) |

## Concrete Anomalies

**Stale read (violates linearizability)**:

```text
t=0  Alice writes profile.name = "Alicia" to leader
t=1  Bob reads from replica (lagging)  -> "Alice"
```

**Read-your-writes violation**:

```text
Alice posts a comment -> written to leader
Alice refreshes the page -> read goes to a lagging replica -> comment missing!
Alice posts it again -> duplicate comment
```

Fix: route a user's reads to the leader for a few seconds after they write, or track the write's log position and only read from replicas that have caught up.

**Monotonic reads violation**:

```text
Refresh 1 -> replica A (up to date) shows 10 comments
Refresh 2 -> replica B (lagging)    shows 8 comments
```

Fix: hash the user ID to choose a replica so the same user always reads from the same one.

**Causality violation**:

```text
Alice: "Is anyone free for lunch?"
Bob:   "Yes, me!"   (reply caused by Alice's message)
Carol sees Bob's reply BEFORE Alice's question.
```

Fix: causal consistency – attach dependency metadata (vector clocks, or a "happens-after" ID) so replicas delay showing Bob's reply until Alice's message is visible.

## How Strong Consistency Is Achieved

- **Single leader with synchronous replication** – every write goes through one node; reads from the leader.
- **Consensus protocols (Raft, Paxos)** – a majority of nodes must agree on each log entry. Survives `f` failures with `2f + 1` nodes.
- **Quorums** – R + W > N (with caveats: sloppy quorums and concurrent writes can still break linearizability).
- **TrueTime / commit-wait (Spanner)** – uses tightly bounded clock uncertainty to order transactions globally.

```mermaid
sequenceDiagram
    participant C as Client
    participant L as Leader
    participant F1 as Follower 1
    participant F2 as Follower 2
    C->>L: write x = 5
    L->>F1: append entry
    L->>F2: append entry
    F1-->>L: ack
    Note over L: majority reached, 2 of 3
    L-->>C: OK
    F2-->>L: ack, late
```

## Conflict Resolution in Eventually Consistent Systems

When two replicas accept concurrent writes to the same key, they must converge.

| Strategy | How it works | Downside |
|---|---|---|
| **Last-write-wins (LWW)** | Keep the write with the highest timestamp | Silently drops data; clock skew issues |
| **Version vectors / vector clocks** | Detect concurrent writes; keep both as "siblings" | Application must merge |
| **Application merge** | e.g. union of shopping cart items | Deleted items may reappear |
| **CRDTs** | Data types that merge mathematically (G-Counter, OR-Set, LWW-Register) | Limited set of types; metadata overhead |
| **Operational transform** | Used by collaborative editors | Complex to implement |

Example – a **G-Counter CRDT** for likes across 3 replicas: each replica keeps its own count, `value = sum of all`. Merge = element-wise max. No coordination needed, never loses an increment.

## Choosing a Model

| Feature | Suggested model |
|---|---|
| Bank transfer, stock trading | Linearizable / serializable transactions |
| Username uniqueness | Linearizable (or a single-leader unique index) |
| User editing their own profile | Read-your-writes |
| Comment threads, chat | Causal |
| Like counters, view counts | Eventual (CRDT counters) |
| Product catalog, feed | Eventual with short staleness bound |

## Interview Questions

**Q: What's the difference between linearizability and serializability?**
Linearizability is about single objects and real-time ordering of individual operations. Serializability is about transactions (multi-object): the outcome equals *some* serial order, not necessarily the real-time order. "Strict serializability" combines both.

**Q: A user updates their profile picture and still sees the old one after refresh. What's wrong and how do you fix it?**
Read-your-writes is violated because reads go to a lagging replica or a stale cache. Fixes: read from the leader for that user briefly after a write, invalidate/update the cache on write, or use versioned URLs for the image.

**Q: Why not make everything strongly consistent?**
Strong consistency requires coordination (consensus round trips, possibly cross-region), which increases latency and reduces availability during partitions. Many features don't need it.

**Q: What is a CRDT? Give an example.**
A Conflict-free Replicated Data Type whose merge operation is commutative, associative, and idempotent, so replicas converge regardless of message order. Example: a G-Counter where each node increments its own slot and the total is the sum.

## Key Takeaways

- Consistency is a spectrum: linearizable → causal → session guarantees → eventual.
- Most user-facing bugs with replicas are read-your-writes and monotonic-read violations – both have cheap fixes.
- Strong consistency needs consensus or a single leader, and costs latency.
- Eventually consistent systems need a conflict resolution strategy: LWW, vector clocks, or CRDTs.
- Pick the weakest model that keeps each feature correct.
