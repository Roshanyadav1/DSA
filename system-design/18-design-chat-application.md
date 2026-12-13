---
title: Design a Chat Application
slug: design-chat-application
order: 18
section: Case Studies
summary: A real-time messaging system with 1:1 and group chats, online presence, delivery receipts, and offline delivery, built on WebSockets, a message store partitioned by conversation, and push notifications.
---

## Problem

Design a mobile-first messaging app (like popular messengers): users send text messages to individuals and groups, see when messages are delivered/read, see who is online, and receive messages sent while offline.

## Requirements

### Functional

1. 1:1 chat and group chat (up to 500 members).
2. Message status: sent, delivered, read.
3. Online/offline presence and "last seen".
4. Offline users receive messages on reconnect plus a push notification.
5. Message history synced across a user's devices.
6. Media (images, video) sharing.

### Non-Functional

| Requirement | Target |
|---|---|
| Latency | End-to-end delivery < 200 ms when both users online (same region) |
| Ordering | Messages within a conversation appear in the same order for all participants |
| Durability | A message acknowledged as "sent" must never be lost |
| Availability | 99.99% – prefer availability over strict consistency for presence |
| Scale | 500M DAU, 50B messages/day |
| Security | End-to-end encryption (server sees ciphertext) |

## Capacity Estimation

```text
Messages: 50B/day / 10^5 s ≈ 500k msgs/s average, ~1.5M/s peak
Message size: ~100 B text + 100 B metadata ≈ 200 B
Storage/day: 50B × 200 B = 10 TB/day -> ~3.6 PB/year (× 3 replicas ≈ 11 PB)
   -> need a horizontally scalable, write-optimized store (wide-column)

Concurrent connections: assume 50% of DAU online at peak = 250M WebSockets
   A tuned gateway server holds ~ 500k-1M connections -> ~ 250-500 servers (+ headroom)

Bandwidth: 1.5M/s × 200 B ≈ 300 MB/s ingress; fan-out for groups multiplies egress
Media: 5% of messages with 200 KB average -> 2.5B × 200 KB = 500 TB/day -> object store + CDN
```

## API

Persistent WebSocket for real-time messages; REST for everything else.

```text
WebSocket frames (client <-> chat gateway)
  -> { "type": "send", "client_msg_id": "uuid", "conv_id": "c1", "body": "<ciphertext>" }
  <- { "type": "ack",  "client_msg_id": "uuid", "msg_id": 98213, "ts": 1767600000 }
  <- { "type": "message", "conv_id": "c1", "msg_id": 98213, "from": "u2", "body": "..." }
  -> { "type": "delivered" | "read", "conv_id": "c1", "up_to_msg_id": 98213 }
  <- { "type": "presence", "user": "u2", "status": "online" }

REST
  GET  /v1/conversations?cursor=...                  list conversations
  GET  /v1/conversations/{id}/messages?before=msgId&limit=50   history
  POST /v1/conversations                             create group
  POST /v1/media/upload-url                          get pre-signed upload URL
```

`client_msg_id` makes sends **idempotent** – retries after a dropped connection don't duplicate messages.

## Data Model

```text
messages  (Cassandra / ScyllaDB / HBase)
  PRIMARY KEY ((conv_id, bucket), msg_id)     -- bucket = month, bounds partition size
  msg_id      BIGINT  (per-conversation sequence or Snowflake, sorts by time)
  sender_id   BIGINT
  body        BLOB    (encrypted)
  media_url   TEXT
  created_at  TIMESTAMP
  CLUSTERING ORDER BY (msg_id DESC)

conversations  (SQL or KV)
  conv_id, type (direct | group), name, created_at

conversation_members
  conv_id, user_id, role, joined_at, last_read_msg_id

user_conversations  (inbox index, partitioned by user)
  PRIMARY KEY (user_id, last_activity_ts, conv_id)

sessions  (Redis)
  user_id -> { device_id: gateway_server_id }

presence  (Redis with TTL)
  user_id -> online | last_seen timestamp
```

Partitioning messages by `conv_id` keeps a conversation on one partition → ordered reads with a single range scan.

## High-Level Design

```mermaid
flowchart TB
    A["Client A"] <-->|"WebSocket"| G1["Chat gateway 1"]
    B["Client B"] <-->|"WebSocket"| G2["Chat gateway 2"]
    G1 --> CS["Chat service"]
    G2 --> CS
    CS --> SEQ["Sequencer per conversation"]
    CS --> MS[("Message store - Cassandra")]
    CS --> SR[("Session registry - Redis")]
    CS --> MQ["Message bus - Kafka"]
    MQ --> G1
    MQ --> G2
    MQ --> PN["Push notification service"]
    PN --> APNS["APNs and FCM"]
    G1 --> PS["Presence service"]
    PS --> PR[("Presence - Redis")]
    A -->|"upload media"| OBJ[("Object storage and CDN")]
```

### Sending a Message (Both Online)

```mermaid
sequenceDiagram
    participant A as Client A
    participant G1 as Gateway 1
    participant CS as Chat service
    participant DB as Message store
    participant R as Session registry
    participant G2 as Gateway 2
    participant B as Client B
    A->>G1: send client_msg_id, conv c1
    G1->>CS: forward
    CS->>DB: persist with msg_id
    CS-->>G1: ack msg_id
    G1-->>A: ack, single tick
    CS->>R: where is user B?
    R-->>CS: gateway 2
    CS->>G2: deliver
    G2->>B: message
    B-->>G2: delivered
    G2->>CS: delivered receipt
    CS->>G1: receipt to A, double tick
```

Persist **before** acking the sender: that's what makes "sent" durable.

## Deep Dive 1: Connection Management

- WebSocket gateways are **stateful** (they hold connections) but hold no business data.
- On connect: authenticate, register `user/device → gateway_id` in Redis with a heartbeat TTL.
- Heartbeats every 30 s detect dead connections (mobile networks drop silently).
- L4 load balancer with least-connections spreads connections; on deploy, drain gateways gradually and let clients reconnect with backoff + jitter (avoid reconnect storms).

## Deep Dive 2: Ordering and Delivery Guarantees

- Assign a **monotonic msg_id per conversation** (a sequencer, e.g., Redis `INCR conv:c1:seq`, or a per-partition counter in the owning chat-service shard). Clients sort by msg_id, not by device clock.
- Delivery is **at-least-once**: if no ack from the recipient's device, redeliver; the client dedupes by msg_id.
- **Sync on reconnect**: each device stores `last_synced_msg_id` per conversation and pulls everything newer. This also handles multi-device sync.

## Deep Dive 3: Group Messaging

| Approach | How | Good for |
|---|---|---|
| Fan-out on write | Write one message to the store, then push to each online member's gateway; offline members get a push notification | Small/medium groups (≤ 500) |
| Fan-out on read | Members pull from the group's message log | Huge channels / broadcast (100k+ members) |

For a 500-member group: one DB write, up to 500 lookups in the session registry (batched), messages grouped by gateway to reduce RPCs. Read receipts in big groups are aggregated ("read by 37") to avoid 500 × 500 receipt storms.

## Deep Dive 4: Presence

- Online when a connection exists; heartbeat refreshes a Redis key with TTL (e.g., 60 s); expiry → offline + `last_seen`.
- Presence updates fan out only to users who are **currently viewing** that contact or chat (subscribe on screen open), not to every contact – otherwise presence traffic dwarfs messages.
- Presence is AP and approximate; slight staleness is fine.

## Deep Dive 5: Offline Users and Push

If the session registry has no live connection for a recipient: message is already persisted; the push service sends an APNs/FCM notification (content hidden if E2E encrypted). On app open, the client syncs from `last_synced_msg_id`.

## Deep Dive 6: End-to-End Encryption (brief)

Clients exchange public keys (Signal protocol: identity keys, prekeys, double ratchet). The server only routes ciphertext; it can't read messages, so server-side search is not possible.

## Bottlenecks and Scaling

| Concern | Mitigation |
|---|---|
| 250M connections | Many gateway servers; epoll-based servers (Erlang, Go, Netty) holding ~1M each |
| Hot group conversation | Limit group size; batch fan-out; rate limit senders |
| Cassandra partition too large | Bucket by month: `(conv_id, month)` |
| Cross-region users | Route to home region of the conversation; replicate asynchronously |
| Reconnect storm after outage | Exponential backoff with jitter; admission control at gateways |

## Trade-offs

| Decision | Option A | Option B | Choice and why |
|---|---|---|---|
| Transport | Long polling: simple | WebSocket: bidirectional, low overhead | WebSocket, polling fallback |
| Message store | SQL: transactions | Wide-column: write throughput, partition by conv | Wide-column |
| Ordering source | Client timestamps | Server sequencer per conversation | Server sequencer |
| Group fan-out | On write: low read latency | On read: cheap for huge groups | On write for ≤ 500, on read for channels |
| Presence accuracy | Broadcast all changes | Subscribe only when viewing | Subscribe-on-view |
| Delivery semantics | At-most-once | At-least-once + client dedupe | At-least-once |

## Interview Questions

**Q: How does the server know which gateway a user is connected to?**
A session registry (Redis) maps user/device to gateway ID, updated on connect/disconnect and refreshed by heartbeats.

**Q: How do you guarantee message ordering in a conversation?**
A per-conversation sequence number assigned server-side; messages stored clustered by it; clients render in sequence order and fetch gaps.

**Q: How do you avoid duplicate messages when a client retries?**
The client attaches a unique `client_msg_id`; the server dedupes on it and returns the original ack.

**Q: Why Cassandra for messages?**
Huge, append-heavy write volume, access by conversation in time order (perfect for partition key + clustering key), horizontal scalability and multi-DC replication.

**Q: How would you implement "last seen"?**
Store a timestamp when the presence TTL expires or on disconnect; serve it from Redis with privacy settings applied.

## Key Takeaways

- WebSockets via stateful gateways + a session registry for routing.
- Persist before acking; at-least-once delivery with idempotent client dedupe.
- Per-conversation sequence numbers give consistent ordering.
- Partition messages by conversation in a wide-column store.
- Presence is approximate and should only be pushed to interested viewers.
- Offline delivery = persist + push notification + sync from last seen ID.
