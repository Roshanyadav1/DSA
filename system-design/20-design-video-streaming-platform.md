---
title: Design a Video Streaming Platform
slug: design-video-streaming-platform
order: 20
section: Case Studies
summary: Upload, transcoding, storage, and adaptive bitrate delivery of video at massive scale, with CDNs doing most of the work and a metadata layer for search and recommendations.
---

## Problem

Design a video platform where creators upload videos and viewers watch them on any device with smooth playback, plus basic metadata (title, views, likes) and search.

## Requirements

### Functional

1. Upload videos (up to several GB).
2. Stream videos on web, mobile, and TV with adaptive quality.
3. Video metadata: title, description, thumbnails, view and like counts.
4. Search videos; home page recommendations (high level only).
5. Resume playback where the viewer left off.

### Non-Functional

| Requirement | Target |
|---|---|
| Playback start time | < 2 s |
| Rebuffering | < 0.5% of watch time |
| Availability | 99.99% for playback |
| Upload processing time | Viewable within minutes of upload |
| Durability | Uploaded originals must never be lost |
| Scale | 1B DAU-scale viewing, 500 hours of video uploaded per minute |

## Capacity Estimation

```text
Uploads: 500 hours/min = 30,000 hours of video per hour
  Raw 1080p ≈ 1 GB/hour after creator-side compression -> 30 TB/hour ingest ≈ 720 TB/day
  Transcoded renditions (240p..4K, multiple codecs) ≈ 2-3x original -> ~2 PB/day total
  -> exabyte-scale object storage over years; tiered (hot/warm/cold)

Viewing: 1B views/day, average 10 min watched at ~3 Mbps average bitrate
  per view: 600 s × 3 Mb/s = 1.8 Gb ≈ 225 MB
  total egress: 1B × 225 MB = 225 PB/day ≈ 2.6 TB/s ≈ 21 Tbps average
  -> impossible from origin; CDN must serve > 95% of bytes

Metadata reads: 1B views + browsing ≈ 10B metadata requests/day ≈ 115k/s (peak ~350k/s)
```

Conclusions: **egress bandwidth dominates** → CDN design is the core; **transcoding is compute-heavy** → parallel async pipeline; metadata is a classic read-heavy service.

## API

```text
POST /v1/videos                         -> { video_id, upload_url (pre-signed, resumable) }
PUT  <upload_url> (chunks, resumable)   -> direct to object storage
POST /v1/videos/{id}/complete           -> triggers processing
GET  /v1/videos/{id}                    -> metadata + manifest URL + status
GET  /v1/videos/{id}/manifest.m3u8      -> HLS master playlist (via CDN)
GET  /v1/search?q=...&cursor=...
POST /v1/videos/{id}/progress   body: { position_s: 431 }
POST /v1/videos/{id}/view       (async counted)
```

Uploads go **directly to object storage** via pre-signed URLs, so API servers never proxy gigabytes.

## Data Model

```text
videos (sharded SQL or wide-column, by video_id)
  video_id, owner_id, title, description, duration_s, status (uploading|processing|ready|failed),
  created_at, visibility, original_object_key

renditions
  video_id, resolution (240p..2160p), codec (h264|vp9|av1), bitrate, manifest_key

view_counts (sharded counters, approximate, flushed periodically)
  video_id, count

watch_progress (KV by user)
  PRIMARY KEY (user_id, video_id) -> position_s, updated_at

search index (Elasticsearch): title, description, tags, channel, popularity
```

Video bytes live in object storage as segments: `videos/{id}/{rendition}/seg_00042.ts` (or fMP4).

## High-Level Design

```mermaid
flowchart TB
    CR["Creator"] -->|"step 1 - request upload"| API["Upload API"]
    CR -->|"step 2 - upload chunks"| RAW[("Raw object storage")]
    RAW -->|"step 3 - upload complete event"| Q["Processing queue"]
    Q --> ORC["Transcoding orchestrator"]
    ORC --> W1["Transcode workers"]
    W1 --> ENC[("Encoded segments storage")]
    ORC --> META[("Video metadata DB")]
    ORC --> SI["Search indexer"]
    ENC --> ORIG["Origin and shield"]
    ORIG --> CDN["CDN edges and ISP caches"]
    V["Viewer"] -->|"metadata"| MAPI["Video API"]
    MAPI --> META
    MAPI --> MC[("Metadata cache")]
    V -->|"manifest and segments"| CDN
    V -->|"heartbeats, progress"| EV["Event pipeline - Kafka"]
    EV --> AN["Analytics and view counts"]
```

## Deep Dive 1: Transcoding Pipeline

Raw uploads arrive in many formats. We produce multiple **renditions** for different devices and networks:

| Rendition | Resolution | Bitrate (H.264, approx) |
|---|---|---|
| 240p | 426×240 | 0.4 Mbps |
| 480p | 854×480 | 1.2 Mbps |
| 720p | 1280×720 | 3 Mbps |
| 1080p | 1920×1080 | 5-6 Mbps |
| 4K | 3840×2160 | 15-25 Mbps |

Steps (a DAG of tasks):

1. **Validate** and inspect (codec, duration, corrupt files, content moderation scan).
2. **Split** the video into GOP-aligned chunks (e.g., 10 s).
3. **Transcode chunks in parallel** across many workers (1 hour of video → 360 chunks → finish in minutes).
4. **Package** into HLS/DASH segments (2-6 s) with manifests.
5. Generate **thumbnails**, extract audio tracks, captions.
6. Mark ready; publish event → search indexer, notifications to subscribers.

Use a workflow engine (DAG orchestrator) with retries per task, idempotent outputs (deterministic object keys), and priority queues (popular creators first; re-encode to AV1 later only for popular videos to save bandwidth).

## Deep Dive 2: Adaptive Bitrate Streaming (HLS/DASH)

```text
master.m3u8
  #EXT-X-STREAM-INF:BANDWIDTH=400000,RESOLUTION=426x240
  240p/index.m3u8
  #EXT-X-STREAM-INF:BANDWIDTH=3000000,RESOLUTION=1280x720
  720p/index.m3u8
  #EXT-X-STREAM-INF:BANDWIDTH=6000000,RESOLUTION=1920x1080
  1080p/index.m3u8
```

The player downloads the master playlist, then fetches small segments over plain HTTP. After each segment it measures throughput and buffer level, and picks the next segment's rendition. Network gets worse → drop to 480p without stopping. Plain HTTP segments mean **any CDN can cache them**.

```mermaid
sequenceDiagram
    participant P as Player
    participant CDN as CDN edge
    P->>CDN: GET master.m3u8
    CDN-->>P: list of renditions
    P->>CDN: GET 720p seg 1
    CDN-->>P: segment, fast download
    P->>CDN: GET 1080p seg 2
    CDN-->>P: segment, slow download
    Note over P: buffer dropping, switch down
    P->>CDN: GET 480p seg 3
```

## Deep Dive 3: Content Delivery

- **Multi-tier caching**: ISP-embedded caches / edge PoPs → regional shield → origin.
- **Popularity is extremely skewed**: a small % of videos get most views. Proactively **push** trending videos to edges during off-peak hours; long-tail videos are pulled on demand.
- **Open-connect style appliances** inside ISPs drastically cut transit cost for the biggest platforms.
- Long-tail requests may go to origin; keep a shield tier so the origin sees one request per region.
- Use **signed URLs/tokens** for private or paid content, and DRM for premium content.

## Deep Dive 4: View Counts and Metadata

- Metadata service: read-heavy, cache-aside with Redis, CDN-cacheable for public videos.
- View counts: player emits events → Kafka → stream aggregation (dedupe bots, count valid views) → update counters in batches. Counts are eventually consistent and approximate in real time.
- Watch progress: write every ~10 s from the client to a KV store; last-write-wins.

## Bottlenecks and Scaling

| Concern | Mitigation |
|---|---|
| Egress bandwidth cost | CDN, ISP caches, efficient codecs (VP9/AV1) for popular videos |
| Transcoding backlog spikes | Autoscaling worker pools, spot instances, priority queues |
| Large upload failures | Resumable chunked uploads (multipart upload) |
| Hot new video (premiere) | Pre-warm CDN; request coalescing at shield |
| Storage growth | Tier cold videos to cheaper storage; delete unpopular high-bitrate renditions and re-create on demand |

## Trade-offs

| Decision | Option A | Option B | Choice |
|---|---|---|---|
| Streaming protocol | Progressive MP4 download | HLS/DASH adaptive segments | HLS/DASH |
| Codec | H.264 only: universal | Add VP9/AV1: 30-50% smaller | H.264 for all + AV1 for popular |
| CDN fill | Pull: simple | Push trending: higher hit ratio | Both |
| Transcode granularity | Whole file per worker | Chunked parallel | Chunked |
| View count | Exact synchronous | Approximate streaming | Approximate |
| Segment length | 2 s: fast switching | 6-10 s: fewer requests, better compression | 4-6 s |

## Interview Questions

**Q: How does adaptive bitrate streaming work?**
The video is encoded at multiple bitrates and split into short segments listed in manifests. The player measures throughput and buffer health and chooses the bitrate per segment, fetched over HTTP from a CDN.

**Q: Why upload directly to object storage?**
It avoids pushing gigabytes through application servers, supports resumable multipart uploads, and scales independently.

**Q: How do you make transcoding fast?**
Split the video into chunks, transcode them in parallel across a worker fleet, then stitch/package. Use a DAG orchestrator with per-task retries.

**Q: Where does most of the cost come from, and how do you reduce it?**
Egress bandwidth. Reduce with CDN/ISP caching, better codecs for popular content, and right-sizing default bitrates per device.

## Key Takeaways

- Bandwidth, not compute or metadata, dominates video systems – the CDN is the architecture.
- Upload → raw storage → async DAG of chunked parallel transcodes → segments in object storage.
- HLS/DASH adaptive bitrate keeps playback smooth on changing networks.
- Push trending content to edges; pull the long tail.
- Metadata and counters are standard read-heavy and eventually consistent services.
