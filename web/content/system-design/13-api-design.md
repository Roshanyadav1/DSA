---
title: API Design – REST, GraphQL, gRPC
slug: api-design
order: 13
section: Building Blocks
summary: How to design clean, evolvable APIs, choosing between REST, GraphQL, and gRPC, and getting pagination, idempotency, versioning, and errors right.
---

## What & Why

An API is the contract between your system and its clients. A good API is **predictable**, **hard to misuse**, **evolvable without breaking clients**, and **efficient** over real networks. In interviews, defining the API early forces you to pin down exactly what the system does.

## REST

Resources identified by URLs; standard HTTP verbs operate on them.

| Verb | Semantics | Idempotent | Safe | Example |
|---|---|---|---|---|
| GET | Read | Yes | Yes | `GET /users/42` |
| POST | Create / action | No | No | `POST /orders` |
| PUT | Replace entire resource | Yes | No | `PUT /users/42` |
| PATCH | Partial update | Not necessarily | No | `PATCH /users/42` |
| DELETE | Remove | Yes | No | `DELETE /posts/7` |

### Resource Design Example (Blogging)

```text
GET    /v1/users/{userId}/posts?limit=20&cursor=abc   list a user's posts
POST   /v1/posts                                      create a post
GET    /v1/posts/{postId}                              get a post
PATCH  /v1/posts/{postId}                              edit
DELETE /v1/posts/{postId}                              delete
POST   /v1/posts/{postId}/likes                        like (action as sub-resource)
GET    /v1/posts/{postId}/comments?limit=50            list comments
```

Guidelines: plural nouns, nest only one level, use query params for filtering/sorting, return proper status codes.

| Code | Meaning |
|---|---|
| 200 / 201 / 204 | OK / Created / No content |
| 400 | Bad request (validation) |
| 401 / 403 | Not authenticated / not authorized |
| 404 | Not found |
| 409 | Conflict (duplicate, version mismatch) |
| 429 | Too many requests (rate limited) |
| 500 / 503 | Server error / unavailable (retry later) |

## GraphQL

A single endpoint; the client sends a query describing exactly the fields it needs.

```text
query {
  user(id: 42) {
    name
    posts(first: 10) { title likeCount }
  }
}
```

- Pros: no over/under-fetching, one round trip for nested data (great for mobile), strongly typed schema, easy evolution by adding fields.
- Cons: HTTP caching is harder (POST to one URL), N+1 resolver problem (use DataLoader batching), expensive queries need depth/complexity limits, more complex server.

## gRPC

RPC framework using Protocol Buffers over HTTP/2.

```text
service FeedService {
  rpc GetFeed (GetFeedRequest) returns (GetFeedResponse);
  rpc StreamUpdates (StreamRequest) returns (stream FeedItem);
}
```

- Pros: compact binary encoding (3-10x smaller than JSON), fast, code generation, streaming (client, server, bidirectional), deadlines and cancellation built in.
- Cons: not browser-native (needs gRPC-Web proxy), not human-readable, HTTP/2 requires L7-aware load balancing.

## Comparison

| | REST | GraphQL | gRPC |
|---|---|---|---|
| Transport | HTTP/1.1 or 2, JSON | HTTP, JSON | HTTP/2, Protobuf |
| Best for | Public APIs, CRUD, cacheable resources | Client-driven UIs, aggregating many backends | Internal service-to-service, low latency, streaming |
| Caching | Excellent (HTTP caches, CDN) | Hard | Custom |
| Payload efficiency | Medium | Good (exact fields) | Excellent |
| Tooling / familiarity | Universal | Good | Good, steeper curve |

Typical architecture: **REST or GraphQL at the edge** (for browsers and mobile), **gRPC between internal services**.

## Real-time APIs

| Technique | How | Use |
|---|---|---|
| Short polling | Client asks every N seconds | Simple, wasteful |
| Long polling | Server holds request until data or timeout | Fallback for real-time |
| Server-Sent Events | One-way stream server → client over HTTP | Notifications, live scores |
| WebSockets | Full-duplex persistent connection | Chat, multiplayer, collaboration |
| Webhooks | Server calls client's URL on events | Server-to-server integrations (payments) |

## Pagination

| Type | Request | Pros | Cons |
|---|---|---|---|
| **Offset** | `?limit=20&offset=40` | Simple, jump to page N | Slow for big offsets (DB scans and discards); duplicates/skips when data changes |
| **Cursor / keyset** | `?limit=20&cursor=eyJpZCI6MTIzfQ` | Stable under inserts, O(log n) per page via index | Can't jump to arbitrary page |
| **Page token** | Opaque token from server | Server can change implementation | Same as cursor |

Keyset query behind a cursor:

```text
SELECT * FROM posts
WHERE user_id = 42 AND (created_at, id) < ('2026-01-05 10:00', 9876)
ORDER BY created_at DESC, id DESC
LIMIT 20;
```

Return `next_cursor` encoding the last row's `(created_at, id)`. Use cursor pagination for feeds and any large or live list.

## Idempotency

Networks fail *after* the server processed a request but *before* the client got the response. The client retries. Without idempotency, the customer is charged twice.

**Idempotency keys**: the client generates a unique key per logical operation and sends it in a header.

```mermaid
sequenceDiagram
    participant C as Client
    participant S as Payment API
    participant DB as Store
    C->>S: POST /payments, Idempotency-Key k1
    S->>DB: insert k1 status processing
    S->>S: charge card
    S->>DB: save k1 with response
    S--xC: response lost in network
    C->>S: retry POST /payments, Idempotency-Key k1
    S->>DB: lookup k1
    DB-->>S: found, stored response
    S-->>C: same 201 response, no second charge
```

Details: store keys with a TTL (e.g., 24 h); use a unique constraint so concurrent duplicates conflict; if the first request is still processing, return 409 or wait.

## Versioning & Evolution

- URL versioning (`/v1/`) – explicit and simple; header versioning – cleaner URLs.
- **Additive changes are safe**: new optional fields, new endpoints.
- **Breaking changes** (removing/renaming fields, changing types) need a new version and a deprecation period.
- Clients must ignore unknown fields (Protobuf does this by design).

## Other Essentials

- **Authentication**: OAuth 2.0 / OIDC for users, API keys or mTLS for services, short-lived JWT access tokens.
- **Rate limiting**: return 429 with `Retry-After` and `X-RateLimit-Remaining`.
- **Consistent errors**: `{ "error": { "code": "INSUFFICIENT_FUNDS", "message": "...", "request_id": "..." } }`.
- **Timeouts and deadlines** propagate through the call chain.
- **Batch endpoints** to reduce round trips (`POST /users:batchGet`).

## Common Pitfalls

- Verbs in URLs (`/getUser`) and inconsistent naming.
- Offset pagination for infinite feeds.
- Non-idempotent POSTs for payments or orders without idempotency keys.
- Exposing internal DB schema directly as the API.
- Breaking changes without versioning.

## Interview Questions

**Q: REST vs gRPC – which would you use for microservice communication?**
gRPC for internal calls: smaller payloads, strict contracts, streaming, deadlines. REST for public APIs where browser compatibility, caching, and ease of use matter.

**Q: Why is cursor pagination better than offset for a feed?**
Offset pagination degrades with large offsets and shows duplicates or skips items when new posts arrive. Cursor pagination uses an index seek from the last seen item, so it's fast and stable.

**Q: How do you make a payment API safe to retry?**
Require an idempotency key; persist the key with the result atomically; on retry with the same key, return the stored result instead of processing again.

**Q: When does GraphQL shine?**
When many client types need different shapes of data aggregated from multiple backends, and you want to avoid many round trips or over-fetching on mobile.

## Key Takeaways

- Define the API early – it clarifies scope.
- REST for public and cacheable APIs, GraphQL for flexible client-driven aggregation, gRPC for internal service calls.
- Use cursor pagination for large or live lists.
- Make mutating operations idempotent with idempotency keys.
- Evolve additively; version for breaking changes.
