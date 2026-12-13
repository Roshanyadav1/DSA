---
title: Databases – SQL vs NoSQL & Indexing
slug: databases
order: 9
section: Building Blocks
summary: How to choose between relational and NoSQL databases, what ACID and BASE mean in practice, and how B-tree and LSM-tree indexes make queries fast.
---

## What & Why

The database is usually the most important and hardest-to-change decision in a design. The right choice comes from the **data shape** and the **access patterns**, not from popularity.

Ask these questions first:

1. What are the entities and relationships?
2. What are the top 3-5 queries, and how often does each run?
3. Read-heavy or write-heavy? What volume?
4. Do we need multi-row transactions?
5. What consistency is required?

## Relational (SQL) Databases

Data lives in tables with a fixed schema; relationships are expressed with foreign keys and joins. Examples: PostgreSQL, MySQL, SQL Server, Oracle; distributed: CockroachDB, Spanner, Aurora.

**ACID** transactions:

| Property | Meaning | Example |
|---|---|---|
| Atomicity | All or nothing | Transfer debits A and credits B, or neither |
| Consistency | Constraints hold before and after | Balance never negative if a CHECK says so |
| Isolation | Concurrent transactions don't see each other's partial work | Two transfers don't double-spend |
| Durability | Committed data survives crashes | Write-ahead log flushed to disk |

### Isolation Levels

| Level | Prevents | Still allows |
|---|---|---|
| Read uncommitted | Nothing much | Dirty reads |
| Read committed (Postgres default) | Dirty reads | Non-repeatable reads, phantoms |
| Repeatable read / snapshot | Non-repeatable reads | Write skew |
| Serializable | All anomalies | Lower throughput, aborts/retries |

## NoSQL Families

| Type | Model | Examples | Great for | Weak at |
|---|---|---|---|---|
| **Key-value** | `key → blob` | Redis, DynamoDB, Riak | Sessions, caches, carts, simple lookups | Queries by value, relationships |
| **Document** | `key → JSON doc` | MongoDB, Couchbase, Firestore | Flexible schemas, nested objects (product catalog, CMS) | Cross-document joins |
| **Wide-column** | Partition key → sorted rows of columns | Cassandra, HBase, Bigtable, ScyllaDB | Massive write throughput, time series, messages | Ad-hoc queries, transactions |
| **Graph** | Nodes and edges | Neo4j, Neptune | Social graphs, recommendations, fraud rings | Large aggregate scans |
| **Time-series** | Timestamped metrics | InfluxDB, TimescaleDB, Prometheus | Metrics, IoT | General-purpose queries |
| **Search** | Inverted index | Elasticsearch, OpenSearch, Solr | Full-text search, log analytics | Primary source of truth |

NoSQL systems often follow **BASE**: Basically Available, Soft state, Eventually consistent.

## SQL vs NoSQL Decision Table

| Factor | Lean SQL | Lean NoSQL |
|---|---|---|
| Relationships and joins | Many, complex | Few; data accessed by key |
| Transactions | Multi-row, multi-table required | Single-item atomicity is enough |
| Schema | Stable, well-defined | Evolving, heterogeneous |
| Scale | Up to a few TB, ~10k-50k writes/s on one primary | Hundreds of TB, 100k+ writes/s |
| Query patterns | Ad-hoc, analytical, unknown upfront | Known, narrow, high-volume |
| Consistency | Strong needed | Eventual acceptable |

**Rule of thumb**: start with PostgreSQL unless you have a concrete reason not to. Use NoSQL for a specific workload that SQL can't handle well (e.g., chat messages at billions/day → Cassandra).

### Polyglot Persistence Example (E-commerce)

| Data | Store | Why |
|---|---|---|
| Orders, payments, inventory | PostgreSQL | Transactions and constraints |
| Product catalog | MongoDB / document store | Flexible attributes per category |
| Product search | Elasticsearch | Full-text, facets |
| Sessions, carts | Redis | Fast KV with TTL |
| Clickstream events | Cassandra / object storage | High write volume |
| Recommendations | Graph DB or precomputed KV | Relationship traversal |

## Indexing

Without an index, `SELECT * FROM users WHERE email = 'a@b.com'` scans every row: O(n). With an index: O(log n).

### B-Tree / B+Tree Indexes (default in SQL DBs)

- Balanced tree with high fan-out (hundreds of keys per node); a billion rows is ~4 levels deep.
- Leaves are linked → efficient range scans (`WHERE created_at BETWEEN ...`).
- Updates modify pages in place → random writes.

```text
                    [ 50 | 100 ]
                   /     |      \
          [10|20|30]  [60|70|80]  [120|150]
              |            |           |
          leaf pages linked left-to-right for range scans
```

### LSM-Tree (Log-Structured Merge) – used by Cassandra, RocksDB, LevelDB

1. Writes go to an in-memory sorted table (**memtable**) + append-only write-ahead log.
2. When full, memtable is flushed to disk as an immutable sorted file (**SSTable**).
3. Background **compaction** merges SSTables, removing overwritten/deleted values.
4. Reads check memtable, then SSTables (newest first), using **Bloom filters** to skip files.

| | B-Tree | LSM-Tree |
|---|---|---|
| Writes | Slower (random I/O) | Very fast (sequential) |
| Reads | Fast, predictable | Can touch multiple files |
| Space | Some fragmentation | Write/space amplification from compaction |
| Best for | Read-heavy, OLTP | Write-heavy (logs, messages, metrics) |

### Index Types and Tips

| Index | Use |
|---|---|
| Primary / clustered | Rows physically ordered by this key (InnoDB) |
| Secondary | Extra lookup paths; each adds write cost |
| Composite `(a, b, c)` | Serves queries on `a`, `a,b`, `a,b,c` – **leftmost prefix rule** |
| Covering | Index contains all needed columns → no table lookup |
| Hash | Exact match only, O(1) |
| Inverted | Full-text search (word → doc list) |
| Geospatial (R-tree, geohash, S2) | "Nearby" queries |

Example: query `WHERE user_id = ? ORDER BY created_at DESC LIMIT 20` → composite index `(user_id, created_at DESC)` makes it a single index range scan.

**Cost of indexes**: every insert/update must update every index; more storage; write amplification. Index the queries you actually run.

## Normalization vs Denormalization

- **Normalize** (3NF) to avoid duplication and update anomalies – default for OLTP.
- **Denormalize** to avoid joins on hot read paths: store `author_name` inside the post row, or precompute a feed table. The price: updates must touch multiple places.

## OLTP vs OLAP

| OLTP | OLAP |
|---|---|
| Many small transactions | Few huge analytical queries |
| Row-oriented storage | Column-oriented storage (Redshift, BigQuery, ClickHouse) |
| Latency in ms | Seconds to minutes |
| Current state | Historical data, aggregates |

Don't run analytics on the primary OLTP database – replicate to a warehouse via CDC or ETL.

## Common Pitfalls

- Choosing NoSQL "for scale" when data easily fits in Postgres.
- Choosing Cassandra and then needing ad-hoc queries or joins.
- Missing indexes on foreign keys and filter columns; or indexing everything.
- `SELECT *` and N+1 query patterns from ORMs.
- Using the search index as the source of truth.

## Interview Questions

**Q: When would you pick Cassandra over PostgreSQL?**
When the workload is write-heavy at large scale (hundreds of thousands of writes per second), access is by a known partition key (e.g., chat messages by conversation ID), multi-region availability matters, and eventual consistency is acceptable.

**Q: How does a B-tree index speed up a query, and what does it cost?**
It turns a full scan into an O(log n) tree traversal and supports range scans via linked leaves. It costs extra storage and slows every write that modifies indexed columns.

**Q: Why are LSM-trees faster for writes?**
They turn random writes into sequential appends (memtable flush + WAL), deferring sorting and merging to background compaction.

**Q: Explain the leftmost prefix rule.**
A composite index on `(a, b, c)` is sorted by a, then b, then c, so it can serve filters on `a`, `(a, b)`, or `(a, b, c)`, but not on `b` alone.

## Key Takeaways

- Choose a database by data shape and access patterns; default to PostgreSQL.
- SQL gives ACID and flexible queries; NoSQL gives horizontal scale and flexible schemas for known access patterns.
- B-trees suit read-heavy OLTP; LSM-trees suit write-heavy workloads.
- Index the queries you run; composite indexes follow the leftmost prefix rule.
- Polyglot persistence: different data, different stores.
