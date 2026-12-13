---
title: CAP Theorem & PACELC
slug: cap-and-pacelc
order: 4
section: Fundamentals
summary: What a distributed system must give up during network partitions (CAP) and during normal operation (PACELC), with real database examples.
---

## What & Why

In a distributed system, machines communicate over a network that can **drop, delay, or reorder** messages. When the network splits nodes into groups that cannot talk to each other (a **partition**), the system must choose between answering requests (possibly with stale data) or refusing them to stay correct.

The CAP theorem formalizes this choice; PACELC extends it to the everyday case when there is no partition.

## The CAP Theorem

For a replicated data store, you can guarantee at most two of:

| Property | Meaning |
|---|---|
| **C**onsistency | Every read sees the most recent write (linearizability) |
| **A**vailability | Every request to a non-failed node gets a non-error response |
| **P**artition tolerance | The system keeps working despite dropped messages between nodes |

Because partitions **will** happen in any real network, P is not optional. The real choice is:

> **During a partition, choose C or A.**

```mermaid
flowchart LR
    subgraph DC1["Datacenter 1"]
        N1["Node A: x = 2"]
    end
    subgraph DC2["Datacenter 2"]
        N2["Node B: x = 1"]
    end
    N1 -.-|"network partition"| N2
    U1["Client 1 writes x = 2"] --> N1
    U2["Client 2 reads x"] --> N2
```

Client 2 reads from Node B, which has not received `x = 2`:

- **CP choice**: Node B refuses (error or timeout) because it can't confirm it has the latest value. Correct but unavailable.
- **AP choice**: Node B returns `x = 1`. Available but stale. Once the partition heals, nodes reconcile.

## CP vs AP Examples

| System | Classification | Behaviour during partition |
|---|---|---|
| ZooKeeper, etcd, Consul | CP | Minority side stops accepting writes (needs quorum) |
| HBase, MongoDB (majority writes) | CP-leaning | Primary on minority side steps down |
| Spanner | CP (with very high availability via private network) | Majority-based Paxos |
| Cassandra, DynamoDB (default), Riak | AP | All replicas accept writes; conflicts resolved later |
| DNS | AP | Serves cached (possibly stale) records |
| Single-node PostgreSQL | CA (not distributed) | No partitions to tolerate, but no fault tolerance |

Many databases are **tunable**: Cassandra with `QUORUM` reads and writes behaves much more like CP for a given key.

## Choosing C or A by Use Case

| Use case | Choose | Why |
|---|---|---|
| Bank balance, inventory decrement | C | Overselling or double-spending is unacceptable |
| Leader election, distributed locks | C | Two leaders = split brain |
| Social media likes, view counts | A | Slightly stale counts are fine |
| Shopping cart (Amazon Dynamo paper) | A | Better to merge carts than to refuse "add to cart" |
| Chat message delivery | A + eventual ordering | Users expect to send even if some replicas lag |

The choice is often **per feature**, not per system.

## PACELC

CAP only talks about partitions, which are rare. PACELC adds the normal case:

```text
If Partition (P):   choose Availability (A) or Consistency (C)
Else (E):           choose Latency (L) or Consistency (C)
```

Even without failures, keeping replicas strongly consistent means waiting for multiple nodes (often across zones) before acknowledging a write – that costs latency.

| System | PACELC | Explanation |
|---|---|---|
| DynamoDB, Cassandra (default) | PA / EL | Prefer availability and low latency |
| MongoDB (default) | PA / EC | Reads from primary are consistent |
| Spanner, CockroachDB | PC / EC | Always consistent, pays latency (commit-wait, consensus) |
| PNUTS (Yahoo) | PC / EL | Per-record master; reads may be stale |
| MySQL async replication | PA / EL (for replica reads) | Replica reads can be stale |

## Quorums: Tuning the Trade-off

With `N` replicas, a write must be acknowledged by `W` nodes and a read must query `R` nodes.

```text
If R + W > N  -> every read overlaps the latest write -> strong-ish consistency
If R + W <= N -> reads may miss the latest write      -> eventual consistency
```

| N | W | R | Effect |
|---|---|---|---|
| 3 | 3 | 1 | Fast reads, slow writes, write fails if any node down |
| 3 | 1 | 3 | Fast writes, slow reads |
| 3 | 2 | 2 | Balanced; tolerates 1 node failure for both |
| 3 | 1 | 1 | Fastest, eventual consistency only |

## Common Misconceptions

- **"Pick any 2 of 3"** – you can't drop P in a distributed system. CA only exists on a single node.
- **"AP means no consistency"** – AP systems are usually *eventually* consistent and may offer stronger guarantees per request.
- **"Consistency in CAP = C in ACID"** – no. CAP's C is linearizability across replicas; ACID's C is about invariants (constraints) within a transaction.
- **"Availability = 99.99% uptime"** – CAP's availability is a strict theoretical property (every non-failed node answers), not an SLA.

## Interview Questions

**Q: Why can't we have CA in a distributed system?**
Because network partitions are inevitable. When one occurs, a node that can't reach its peers must either answer (risking inconsistency) or refuse (sacrificing availability). Ignoring partitions isn't an option.

**Q: Is Cassandra CP or AP?**
AP by default (any replica accepts writes, last-write-wins reconciliation). With QUORUM reads and writes it provides strong consistency per key while remaining available as long as a majority of replicas is reachable.

**Q: What does PACELC add over CAP?**
It recognizes that even without partitions, there is a latency vs consistency trade-off, which affects every request, not just rare failures.

**Q: Design a payment ledger – CP or AP?**
CP. Correctness of balances matters more than availability; during a partition it's better to reject or queue a payment than to allow a double spend.

**Q: With N = 5, what W and R give strong consistency while tolerating 2 failures?**
W = 3, R = 3 (R + W = 6 > 5). Both reads and writes still succeed with 2 nodes down.

## Key Takeaways

- Partitions are a fact of life; CAP is really "during a partition, consistency or availability?"
- PACELC: otherwise, latency or consistency? This trade-off affects every normal request.
- Choose per feature: money and locks need C; feeds, counters, and carts usually prefer A.
- Quorums (R + W > N) let you tune between the two.
