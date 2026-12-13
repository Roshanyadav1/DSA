---
title: Message Queues & Event Streaming
slug: message-queues-and-streaming
order: 12
section: Building Blocks
summary: How queues decouple services and absorb spikes, the difference between a task queue and a log like Kafka, delivery semantics, ordering, and patterns like the outbox.
---

## What & Why

A **message queue** lets a producer hand off work to a consumer *asynchronously*. The producer doesn't wait for the work to finish; it just needs the broker to accept the message.

Benefits:

- **Decoupling** – services don't need to know about each other or be up at the same time.
- **Load leveling** – a spike of 50k orders/s is buffered and processed at 5k/s.
- **Fan-out** – one event (order placed) triggers many independent consumers (email, analytics, inventory).
- **Resilience** – if a consumer crashes, messages wait in the queue.

Analogy: a restaurant ticket rail. Waiters (producers) clip orders; cooks (consumers) pull them when ready. Waiters don't stand in the kitchen.

```mermaid
flowchart LR
    API["Order API"] -->|"OrderPlaced"| B["Broker"]
    B --> E["Email service"]
    B --> I["Inventory service"]
    B --> A["Analytics pipeline"]
    B --> F["Fraud check"]
```

## Queue vs Log (RabbitMQ/SQS vs Kafka)

| | Traditional queue (RabbitMQ, SQS) | Log / stream (Kafka, Kinesis, Pulsar) |
|---|---|---|
| Model | Message deleted once acked | Append-only log; messages retained for days or forever |
| Consumers | Compete for messages (work queue) | Each consumer group tracks its own offset |
| Replay | No | Yes – rewind offset |
| Ordering | Per queue (weak with many consumers) | Per partition (strong) |
| Throughput | 10k-100k msgs/s per node | Millions msgs/s per cluster |
| Routing | Rich (exchanges, topics, headers) | By topic and partition key |
| Best for | Task distribution, RPC-like jobs, delayed jobs | Event sourcing, analytics, CDC, high-volume streams |

## Kafka in Depth

```mermaid
flowchart LR
    P1["Producer"] -->|"key = user_42"| T
    subgraph T["Topic: orders"]
        P0["Partition 0"]
        Pa["Partition 1"]
        Pb["Partition 2"]
    end
    P0 --> C1["Consumer 1 - group billing"]
    Pa --> C2["Consumer 2 - group billing"]
    Pb --> C2
    P0 --> D1["Consumer - group analytics"]
    Pa --> D1
    Pb --> D1
```

Key concepts:

- **Topic** – a named stream of records (e.g., `orders`).
- **Partition** – an ordered, append-only log. A topic has many partitions for parallelism. Records with the same **key** go to the same partition → per-key ordering.
- **Offset** – position of a record in a partition. Consumers commit offsets to track progress.
- **Consumer group** – a set of consumers sharing work; each partition is consumed by exactly one consumer in the group. Max useful parallelism = number of partitions.
- **Broker** – a Kafka server; partitions are replicated across brokers (replication factor 3). One replica is the leader; **ISR** (in-sync replicas) are followers that are caught up.
- **acks** – `acks=all` waits for all ISRs (durable); `acks=1` waits for leader only (faster, may lose data).
- **Retention** – time or size-based (e.g., 7 days), or **log compaction** (keep the latest value per key).

Why so fast: sequential disk writes, OS page cache, zero-copy transfer (`sendfile`), batching and compression.

## Delivery Semantics

| Semantics | Meaning | How |
|---|---|---|
| At-most-once | May lose, never duplicates | Commit offset before processing |
| At-least-once | Never loses, may duplicate | Commit offset after processing (default choice) |
| Exactly-once | Each message affects state once | Idempotent producer + transactions (Kafka EOS), or at-least-once + idempotent consumer |

In practice: **at-least-once delivery + idempotent consumers** = effectively-once. Make consumers idempotent by:

- Using a unique message ID and a `processed_ids` table (or unique constraint) to skip duplicates.
- Designing operations to be naturally idempotent (`SET status = 'shipped'` instead of `balance = balance + 10`).

## Ordering

- Kafka guarantees order **within a partition** only.
- Choose the partition key so that events needing order share it (e.g., `order_id` so `created → paid → shipped` stay ordered).
- Retries can reorder messages unless the producer is idempotent / limits in-flight requests.
- Global ordering requires a single partition → no parallelism. Avoid if possible.

## Handling Failures

- **Retries with backoff** for transient errors.
- **Dead-letter queue (DLQ)** for messages that keep failing (poison pills), so they don't block the partition.
- **Visibility timeout** (SQS) – a message taken by a consumer is hidden; if not deleted before timeout, it reappears.
- **Back-pressure** – monitor **consumer lag** (latest offset − committed offset). Growing lag = consumers too slow → scale consumers (up to partition count) or add partitions.

## Key Patterns

### Transactional Outbox

Problem: a service must update its DB *and* publish an event. Doing both separately risks one succeeding and the other failing (dual-write problem).

Solution: in the same DB transaction, insert the event into an `outbox` table. A relay (poller or CDC like Debezium) publishes outbox rows to Kafka.

```mermaid
sequenceDiagram
    participant S as Order service
    participant DB as Database
    participant R as Outbox relay
    participant K as Kafka
    S->>DB: BEGIN, insert order, insert outbox event, COMMIT
    R->>DB: read new outbox rows
    R->>K: publish OrderPlaced
    R->>DB: mark rows sent
```

### Other Patterns

| Pattern | Description |
|---|---|
| Pub/Sub | One event, many independent subscribers |
| Work queue | Many workers share tasks (image resize, email send) |
| Event sourcing | State = replay of an append-only event log |
| CQRS | Separate write model and read models, kept in sync by events |
| Saga | Multi-service transaction as a sequence of local steps with compensating actions |
| Delayed / scheduled messages | Retry later, reminders (SQS delay, RabbitMQ delayed exchange) |

## Sizing Example

```text
Clickstream: 1M events/s at 1 KB = 1 GB/s ingress
Kafka partition throughput ~ 10 MB/s (conservative) -> ~100 partitions minimum
Use ~200 partitions for headroom and consumer parallelism
Retention 3 days: 1 GB/s × 259,200 s ≈ 260 TB × RF 3 ≈ 780 TB  -> consider tiered storage
```

## Common Pitfalls

- Assuming exactly-once delivery and writing non-idempotent consumers.
- Using a queue for synchronous request/response that the user is waiting on.
- Too few partitions (caps parallelism) or a skewed partition key (hot partition).
- No DLQ – one bad message blocks a partition forever.
- Not monitoring consumer lag.

## Interview Questions

**Q: Kafka vs RabbitMQ – how do you choose?**
Kafka for high-throughput event streams, replay, multiple independent consumers, and per-key ordering. RabbitMQ/SQS for task queues with per-message acks, flexible routing, priorities, and delayed messages.

**Q: How do you get exactly-once processing?**
Use at-least-once delivery with idempotent consumers (dedupe on message ID or use idempotent writes), or Kafka transactions when reading from and writing to Kafka.

**Q: How do you preserve order of events for a single order?**
Use `order_id` as the partition key so all events for that order land in the same partition, and process each partition sequentially.

**Q: What is the dual-write problem and how does the outbox pattern solve it?**
Writing to a DB and a broker separately can leave them inconsistent if one fails. The outbox writes the event in the same DB transaction; a relay publishes it afterwards, guaranteeing the event is eventually published if and only if the transaction committed.

## Key Takeaways

- Queues decouple services, level load, and enable fan-out.
- Queues delete on ack; logs (Kafka) retain and allow replay with per-partition ordering.
- Default to at-least-once delivery with idempotent consumers.
- Partition key decides ordering and load distribution.
- Use DLQs, consumer-lag monitoring, and the outbox pattern for reliable event-driven systems.
