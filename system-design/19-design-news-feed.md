---
title: Design a News Feed
slug: design-news-feed
order: 19
section: Case Studies
summary: A social feed that shows posts from people you follow, focusing on fan-out on write vs read, the hybrid approach for celebrities, feed caching, ranking, and pagination.
---

## Problem

Design the home feed of a social network: users publish posts (text, images); each user's home feed shows recent posts from accounts they follow, ranked and paginated.

## Requirements

### Functional

1. Create a post (text + optional media).
2. Follow / unfollow users.
3. View home feed: posts from followed accounts, newest or ranked first, infinite scroll.
4. Like and comment (counts shown on feed items).

### Non-Functional

| Requirement | Target |
|---|---|
| Feed load latency | p99 < 300 ms |
| Freshness | New posts appear in followers' feeds within ~5-10 s |
| Availability | 99.99%; stale feed is better than no feed (AP) |
| Scale | 300M DAU, read-heavy |
| Skew | Some accounts have 100M+ followers |

## Capacity Estimation

```text
Posts: 300M DAU × 0.5 posts/day = 150M posts/day ≈ 1,750 writes/s (peak ~5k)
Feed reads: 300M × 10 feed loads/day = 3B/day ≈ 35k reads/s (peak ~100k)

Average follows: 200; average followers: 200 (heavy-tailed)
Fan-out on write deliveries: 150M posts × 200 = 30B feed inserts/day ≈ 350k/s

Post storage: 1 KB metadata × 150M = 150 GB/day -> ~55 TB/year
Media: 20% with 500 KB images = 15 TB/day -> object storage + CDN

Feed cache: store top 500 post IDs (8 B each) per active user
  300M × 500 × 8 B ≈ 1.2 TB -> Redis cluster (~40 nodes with 32 GB... plus replicas)
```

Key insight: feed reads (100k/s peak) must be cheap → precompute feeds. But fan-out to 100M followers of a celebrity is too expensive → hybrid.

## API

```text
POST /v1/posts
  body: { "text": "...", "media_ids": ["m1"] } -> 201 { "post_id": "..." }

GET /v1/feed?cursor=<opaque>&limit=20
  -> { "items": [ { "post_id", "author", "text", "media", "like_count", "liked_by_me" } ],
       "next_cursor": "..." }

POST   /v1/users/{id}/follow
DELETE /v1/users/{id}/follow
POST   /v1/posts/{id}/likes
```

## Data Model

```text
posts      (sharded by post_id; Cassandra or sharded MySQL)
  post_id (Snowflake, time-sortable), author_id, text, media_urls, created_at

user_posts (by author, for profile pages and pull-based merge)
  PRIMARY KEY (author_id, post_id DESC)

follows    (graph; two tables for both directions)
  followers: PRIMARY KEY (followee_id, follower_id)
  following: PRIMARY KEY (follower_id, followee_id)

feed cache (Redis sorted set per user)
  feed:{user_id} -> ZSET of post_id scored by timestamp or rank, trimmed to 500

counters   (Redis / sharded counters, flushed to DB)
  post:{id}:likes
```

## High-Level Design

```mermaid
flowchart TB
    C["Clients"] --> GW["API gateway"]
    GW --> PS["Post service"]
    GW --> FS["Feed service"]
    GW --> GS["Graph service"]
    PS --> PDB[("Post store")]
    PS --> K["Kafka: post created"]
    K --> FO["Fan-out workers"]
    FO --> GS
    FO --> FC[("Feed cache - Redis")]
    FS --> FC
    FS --> PC[("Post cache")]
    FS --> CEL["Celebrity post lookup"]
    FS --> RK["Ranking service"]
    PC --> PDB
    GS --> GDB[("Follow graph store")]
    C --> CDN["CDN for media"]
```

## Deep Dive 1: Fan-out on Write vs Fan-out on Read

**Fan-out on write (push)**: when a user posts, insert the post ID into every follower's feed cache.

**Fan-out on read (pull)**: when a user opens the feed, fetch recent posts from everyone they follow and merge.

| | Fan-out on write | Fan-out on read |
|---|---|---|
| Read latency | Very low (feed precomputed) | High (query N authors, k-way merge) |
| Write cost | O(followers) per post | O(1) |
| Celebrity with 100M followers | 100M writes per post – unacceptable | Fine |
| Inactive users | Wasted work for users who never log in | No waste |
| Freshness | Delay of fan-out pipeline | Always fresh |

### Hybrid (what large social networks do)

- Normal users (< ~10k followers): **push** post IDs into followers' feeds.
- Celebrities: **don't fan out**. At read time, the feed service merges the user's precomputed feed with recent posts from the few celebrities they follow.
- Inactive users (not logged in for 30 days): skip push; rebuild feed on next login via pull.

```mermaid
sequenceDiagram
    participant U as User
    participant FS as Feed service
    participant FC as Feed cache
    participant CL as Celebrity posts
    participant RK as Ranker
    participant PC as Post cache
    U->>FS: GET /feed
    FS->>FC: ZREVRANGE feed:u 0 199
    FC-->>FS: 200 post IDs
    FS->>CL: recent posts of followed celebrities
    CL-->>FS: 30 post IDs
    FS->>RK: rank 230 candidates
    RK-->>FS: ordered IDs
    FS->>PC: multi-get top 20 posts
    PC-->>FS: post objects
    FS-->>U: 20 items and next cursor
```

Merging sorted lists from celebrities is a k-way merge using a **min-heap** – the same algorithm as "Merge k Sorted Lists".

## Deep Dive 2: The Fan-out Pipeline

1. Post service writes the post, emits `PostCreated` to Kafka (partitioned by author_id).
2. Fan-out workers page through the author's followers (e.g., 5k at a time).
3. For each batch, pipeline `ZADD feed:{follower} ts post_id` + `ZREMRANGEBYRANK` to trim to 500.
4. Scale workers horizontally; monitor consumer lag – this is the freshness SLA.

Deletes and unfollows: remove the post ID lazily – filter at read time against a "deleted" set and the current follow list, plus an async cleanup.

## Deep Dive 3: Ranking

Chronological is simple; ranked feeds increase engagement.

1. **Candidate generation**: precomputed feed + celebrity posts (+ recommendations).
2. **Features**: author affinity (how often you interact), post age, engagement velocity, media type.
3. **Scoring**: lightweight model (logistic regression / GBDT), heavy ML ranking offline or on a smaller candidate set.
4. **Re-ranking**: diversity (don't show 5 posts by the same author), remove seen posts.

Keep ranking within budget (~50 ms) and fall back to chronological if it times out.

## Deep Dive 4: Pagination

Use **cursor pagination**: cursor encodes the score/timestamp and post_id of the last item. Offset pagination breaks because new posts are constantly inserted at the top (duplicates on the next page). For ranked feeds, snapshot the ranked list for the session (cache the ordered IDs for ~10 min) and paginate within it.

## Deep Dive 5: Counters (Likes)

100k likes/s on a viral post would hammer one DB row. Use Redis `INCR` (or sharded counters `post:{id}:likes:{0..15}`) and periodically flush to the DB. Show approximate counts ("1.2M").

## Bottlenecks and Scaling

| Concern | Mitigation |
|---|---|
| Celebrity fan-out | Hybrid push/pull with follower threshold |
| Hot post reads | Post cache replicated; local in-process cache; CDN for media |
| Feed cache memory | Store only IDs, trim to 500, only for active users |
| Fan-out lag spikes | Autoscale workers on Kafka lag; prioritize active users first |
| Graph store hot spots | Shard by user_id; cache follower lists of popular users |

## Trade-offs

| Decision | Option A | Option B | Choice |
|---|---|---|---|
| Feed generation | Push: fast reads | Pull: cheap writes | Hybrid |
| Feed storage | Full post objects in feed | Post IDs only, hydrate on read | IDs only (edits/deletes stay consistent, less memory) |
| Ordering | Chronological | Ranked | Ranked with chronological fallback |
| Consistency | Strong | Eventual (seconds) | Eventual |
| Counters | Exact DB increments | Approximate cached counters | Approximate |

## Interview Questions

**Q: Push or pull for the news feed?**
Hybrid. Push for typical users gives fast reads; pull for celebrities avoids massive write amplification; skip push for inactive users.

**Q: Why store post IDs rather than full posts in feed caches?**
Less memory (8 B vs ~1 KB), and edits/deletes are reflected automatically when hydrating from the post cache.

**Q: How do you handle a user unfollowing someone?**
Filter that author's posts at read time immediately; asynchronously remove their IDs from the feed cache.

**Q: How would you paginate a constantly changing feed?**
Cursor-based pagination keyed on (score, post_id) or a per-session snapshot of the ranked list.

**Q: How do you keep freshness within 5 seconds?**
Fan-out workers consume Kafka with enough parallelism; monitor lag; autoscale; celebrity posts are pulled at read time so they're always fresh.

## Key Takeaways

- Feeds are read-heavy → precompute (fan-out on write) for most users.
- Celebrities break push → hybrid model with pull-at-read for high-follower accounts.
- Feed caches hold only post IDs in sorted sets; hydrate from a post cache.
- Ranking = candidates → features → score → re-rank, with a fallback.
- Cursor pagination and approximate counters are essential at scale.
