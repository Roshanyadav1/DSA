---
title: How to Approach System Design
slug: how-to-approach-system-design
order: 1
section: Fundamentals
summary: A repeatable mental model for turning a vague product prompt into a defensible architecture with explicit trade-offs.
---

## What & Why

System design is the practice of deciding **which components** a product needs, **how they talk to each other**, and **what happens when load grows or parts fail**. Unlike a coding problem, there is no single correct answer. You are judged on:

- **Clarity of thought** – do you understand what you are building before you build it?
- **Reasoning with numbers** – do you know whether you need 1 server or 1,000?
- **Trade-off awareness** – can you say *why* you picked Cassandra over PostgreSQL, and what you gave up?
- **Depth on demand** – can you zoom into any box on the diagram and explain how it works?

Analogy: designing a system is like planning a city. You first ask how many people will live there (scale), what they need (requirements), then lay roads (network), build warehouses (storage), and add fire stations (reliability). You do not start by picking the brand of street lamps.

## The Core Loop

Every design, whether in an interview or at work, follows the same loop:

```mermaid
flowchart LR
    A["Clarify requirements"] --> B["Estimate scale"]
    B --> C["Define APIs"]
    C --> D["Model data"]
    D --> E["High-level design"]
    E --> F["Deep dives"]
    F --> G["Bottlenecks and trade-offs"]
    G -->|"new insight"| A
```

| Step | Question you answer | Output |
|---|---|---|
| Requirements | What must the system do, and how well? | Functional + non-functional list |
| Estimation | How big is it? | QPS, storage, bandwidth numbers |
| API | How do clients interact with it? | 3-6 endpoint signatures |
| Data model | What do we store and how is it accessed? | Entities, keys, access patterns |
| High-level design | Which boxes and arrows? | Diagram with 5-10 components |
| Deep dives | How does the hardest part actually work? | Algorithms, schemas, protocols |
| Bottlenecks | What breaks first at 10x? | Mitigations, trade-off table |

## Functional vs Non-Functional Requirements

**Functional requirements** describe *behaviour*: "users can post a photo", "users see a feed of people they follow".

**Non-functional requirements (NFRs)** describe *qualities*:

| NFR | Typical question | Example target |
|---|---|---|
| Scale | How many users / requests? | 100M DAU, 50k QPS peak |
| Latency | How fast must it feel? | p99 read < 200 ms |
| Availability | How much downtime is acceptable? | 99.99% (52 min/year) |
| Consistency | Can users see stale data? | Feed can be 5 s stale; payments cannot |
| Durability | Can we ever lose data? | Zero loss for messages once acked |
| Cost | Is there a budget? | Prefer commodity hardware |
| Security / compliance | PII, GDPR, encryption? | Encrypt at rest, regional data residency |

A good habit: for every functional requirement, ask *"what NFR applies to this?"* Posting can be slow-ish (500 ms is fine), but reading the feed must be fast because it happens 100x more often.

## Thinking in Read/Write Ratios

Most systems are dominated by one direction of traffic:

- **Read-heavy** (news feed, URL redirect, product catalog): 100:1 or more. Invest in caching, replicas, CDNs, precomputation.
- **Write-heavy** (logging, metrics, IoT telemetry, chat): Invest in append-only storage, partitioning, queues, LSM-tree databases.
- **Balanced** (collaborative editing, ride matching): Focus on low-latency coordination and partitioning by locality.

Stating the ratio early drives almost every later decision.

## Start Simple, Then Scale

Never jump straight to "50 microservices with Kafka". Begin with the simplest design that satisfies the functional requirements:

```mermaid
flowchart LR
    C["Client"] --> S["Single app server"]
    S --> D[("Single database")]
```

Then evolve it as each NFR demands:

```mermaid
flowchart LR
    C["Clients"] --> CDN["CDN"]
    C --> LB["Load balancer"]
    LB --> S1["App server 1"]
    LB --> S2["App server 2"]
    LB --> S3["App server N"]
    S1 --> R[("Cache")]
    S2 --> R
    S3 --> R
    S1 --> P[("Primary DB")]
    S2 --> P
    S3 --> P
    P --> RP[("Read replicas")]
    S1 --> Q["Queue"]
    Q --> W["Workers"]
```

Each box you add should be justified by a sentence: "We add a cache because reads are 100x writes and the hot set is only 20 GB."

## A Worked Mini-Example: Photo Sharing

**Prompt**: "Design a photo sharing app."

1. **Clarify** – Upload photos, follow users, view a feed. 50M DAU. Feeds can be a few seconds stale. Photos must never be lost.
2. **Estimate** – Each user uploads 0.2 photos/day → 10M uploads/day ≈ 115 writes/s (peak ~350). Each photo 2 MB → 20 TB/day of storage. Feed views 20/day per user → 1B/day ≈ 11.5k reads/s.
3. **API** – `POST /photos`, `GET /feed?cursor=`, `POST /follow/{userId}`.
4. **Data** – Photo metadata in a relational or wide-column DB; blobs in object storage (S3-like); follow graph in a KV or graph store.
5. **High-level** – Upload service writes blob to object storage, metadata to DB, emits an event; feed service fans out to followers' feed caches; CDN serves images.
6. **Deep dive** – Fan-out on write vs read (see the News Feed chapter).
7. **Bottlenecks** – Celebrity users with 100M followers; hot partitions; CDN cost.

## Common Pitfalls

- **Diving into details too early** – choosing a database before knowing the access pattern.
- **Ignoring numbers** – "we will shard it" when the whole dataset fits on one machine.
- **Single points of failure** – one database, one load balancer, no replicas.
- **Buzzword architecture** – adding Kafka, Kubernetes, and GraphQL without saying why.
- **No trade-offs** – every choice has a cost; if you can't name it, you don't fully understand the choice.
- **Forgetting the client** – mobile networks, offline mode, retries, and idempotency matter.

## Interview Questions

**Q: Why ask about non-functional requirements before drawing anything?**
Because they decide the architecture. A system with 100 users and one with 100M users that do "the same thing" look completely different. Latency, consistency, and availability targets pick your storage and replication strategy.

**Q: How do you decide when a design is "good enough"?**
When it meets every stated requirement with headroom (typically 2-3x of peak estimate), has no single point of failure for critical paths, and you can explain what breaks first and how you'd fix it.

**Q: What do you do if the interviewer gives you almost no requirements?**
Propose reasonable assumptions out loud ("I'll assume 10M DAU and read-heavy traffic, is that okay?") and write them down. Driving the scoping is itself a signal of seniority.

**Q: How many components should a high-level diagram have?**
Usually 5-10. Enough to show clients, entry point, services, storage, cache, and async processing. More boxes means less time for depth.

## Key Takeaways

- Follow the loop: requirements → estimates → API → data → high-level → deep dive → bottlenecks.
- Non-functional requirements drive architecture; write them down with numbers.
- Identify the read/write ratio early; it determines caching, storage, and replication choices.
- Start with the simplest working design and add components only when a requirement justifies them.
- Every decision should come with a trade-off you can articulate.
