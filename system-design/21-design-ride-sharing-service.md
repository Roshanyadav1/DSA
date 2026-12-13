---
title: Design a Ride Sharing Service
slug: design-ride-sharing-service
order: 21
section: Case Studies
summary: Real-time location ingestion, geospatial indexing to find nearby drivers, matching, trip state machines, and surge pricing for a ride-hailing app.
---

## Problem

Design a ride-hailing service: riders request a ride, nearby drivers are matched, both see each other's live location, and the trip is tracked to completion and paid.

## Requirements

### Functional

1. Drivers continuously report location and availability.
2. Rider sees nearby drivers on a map and an ETA/price estimate.
3. Rider requests a ride; the system matches a driver who accepts or declines.
4. Live tracking of the driver for the rider during pickup and trip.
5. Trip lifecycle: requested → accepted → arrived → in progress → completed/cancelled.
6. Fare calculation, payment, and ratings.

### Non-Functional

| Requirement | Target |
|---|---|
| Matching latency | Match within a few seconds |
| Location freshness | Driver position on rider's map < 5 s old |
| Consistency | A driver must never be assigned two trips at once (strong) |
| Availability | 99.99% for ride requests |
| Scale | 10M active drivers worldwide at peak, 20M trips/day |

## Capacity Estimation

```text
Location updates: drivers send every 4 s
  peak online drivers 5M -> 5M / 4 = 1.25M updates/s
  payload ~ 100 B -> 125 MB/s ingest
  -> keep current location in memory; stream history to cheap storage

Trips: 20M/day ≈ 230 trips/s average, ~1,000/s peak
Nearby-driver queries: riders opening the app ~ 10x trips -> ~ 10k/s peak

Location history: 1.25M/s × 100 B × 86,400 ≈ 10 TB/day -> object storage / time-series, compacted

Trip records: 20M × 2 KB = 40 GB/day -> fine for sharded SQL
```

Key insights: location writes are the firehose (**write-heavy, ephemeral**), trip state is low volume but **needs strong consistency**.

## API

```text
Driver app (WebSocket or frequent HTTP)
  POST /v1/drivers/location   { lat, lng, heading, speed, ts, status: available|on_trip }
  <- push: { type: "ride_offer", trip_id, pickup, expires_in_s: 15 }
  POST /v1/trips/{id}/accept | /decline | /arrived | /start | /complete

Rider app
  GET  /v1/drivers/nearby?lat=..&lng=..          -> [ {driver_id, lat, lng} ]  (anonymized)
  POST /v1/estimates  { pickup, dropoff }        -> { eta_s, price, surge_multiplier, quote_id }
  POST /v1/trips      { quote_id, pickup, dropoff, payment_method }  (Idempotency-Key header)
  GET  /v1/trips/{id}                            -> state, driver, live location stream
```

## Data Model

```text
driver_locations (in-memory: Redis GEO / custom geo index), keyed by geo cell
  cell_id -> set of { driver_id, lat, lng, ts }
  driver:{id} -> { lat, lng, cell_id, status, ts }   TTL 30 s

trips (sharded PostgreSQL by trip_id or city)
  trip_id, rider_id, driver_id, status, pickup, dropoff, quote_id, fare,
  requested_at, accepted_at, started_at, completed_at, version

drivers / riders (SQL): profile, vehicle, rating, payment methods

location_history (time-series or object storage, by trip_id) for routes, disputes, fares
```

## High-Level Design

```mermaid
flowchart TB
    D["Driver app"] <-->|"WebSocket"| GWD["Driver gateway"]
    R["Rider app"] <-->|"WebSocket and REST"| GWR["Rider gateway"]
    GWD --> LS["Location service"]
    LS --> GI[("Geo index - in memory, sharded by region")]
    LS --> K["Kafka location stream"]
    K --> HIST[("Location history")]
    K --> SURGE["Surge pricing"]
    GWR --> PR["Pricing and ETA service"]
    PR --> MAP["Maps and routing service"]
    PR --> SURGE
    GWR --> TS["Trip service"]
    TS --> MT["Matching service"]
    MT --> GI
    MT --> GWD
    TS --> TDB[("Trip DB - sharded SQL")]
    TS --> PAY["Payment service"]
    GWR --> TRK["Live tracking"]
    TRK --> GI
```

## Deep Dive 1: Geospatial Indexing

Query: "available drivers within 2 km of (lat, lng)". A full scan over 5M drivers is impossible at 10k QPS.

| Index | Idea | Notes |
|---|---|---|
| **Geohash** | Encode lat/lng into a base32 string; shared prefix = nearby. Precision 6 ≈ 1.2 km × 0.6 km cells | Simple, works in any KV store; edge effects → query the cell + 8 neighbours |
| **Quadtree** | Recursively split regions into 4 until each holds ≤ N drivers | Adapts to density (Manhattan vs desert); in-memory tree, needs rebuild/update logic |
| **S2 / H3 cells** | Hierarchical cells on a sphere (squares or hexagons) | Uniform cell sizes, neat neighbour math (H3 hexagons have equal-distance neighbours) |
| **R-tree** | Bounding-box tree (PostGIS) | Great for static data; heavy for 1M updates/s |

**Design**: H3 (or geohash) cells at ~1 km resolution. Location service maintains `cell → driver set` in memory (sharded by region/city). On update: if the driver changed cells, remove from old, add to new. Query: compute the rider's cell + k-ring of neighbours, collect drivers, filter by exact distance and status, sort by ETA.

```text
rider at cell X
k = 1 ring -> X plus 6 neighbouring hexes (H3) -> candidate drivers
not enough? expand to k = 2
```

This is BFS on a grid – the same idea as expanding layers in "Rotting Oranges" or multi-source BFS.

## Deep Dive 2: Matching

```mermaid
sequenceDiagram
    participant R as Rider
    participant TS as Trip service
    participant MT as Matching
    participant GI as Geo index
    participant D as Driver
    R->>TS: POST /trips with quote and idempotency key
    TS->>TS: create trip REQUESTED
    TS->>MT: find driver
    MT->>GI: nearby available drivers
    GI-->>MT: candidates ranked by ETA
    MT->>MT: lock best driver, set status OFFERED
    MT->>D: ride offer, 15 s to accept
    D-->>MT: accept
    MT->>TS: assign driver, conditional update
    TS-->>R: driver assigned, ETA 4 min
```

Key points:

- **No double assignment**: lock the driver atomically (`SET driver:{id}:lock trip_id NX EX 20` in Redis, or a conditional update `UPDATE drivers SET status='offered', trip=? WHERE id=? AND status='available'`). Only one trip can win.
- **Timeouts**: if the driver doesn't accept in 15 s, release lock, offer the next candidate.
- **Batch matching** (more advanced): collect requests over a 1-2 s window per area and solve an assignment problem (minimize total ETA) instead of greedy nearest-driver – better global efficiency.
- **Partition by city/region**: matching is local, so each region's matching service runs independently – natural sharding.

## Deep Dive 3: Trip State Machine

```mermaid
stateDiagram-v2
    [*] --> Requested
    Requested --> Matching
    Matching --> Accepted: driver accepts
    Matching --> Cancelled: no driver found
    Accepted --> Arrived
    Accepted --> Cancelled: rider or driver cancels
    Arrived --> InProgress: trip started
    InProgress --> Completed
    Completed --> [*]
    Cancelled --> [*]
```

Store in a strongly consistent DB; every transition is a conditional update on `(status, version)` → optimistic concurrency. Emit each transition as an event (outbox) for notifications, payments, analytics.

## Deep Dive 4: Live Tracking

During a trip, the rider subscribes to the driver's location. Location service publishes updates for `driver_id` to a pub/sub channel; the rider gateway holding the rider's WebSocket forwards them. Client-side interpolation smooths the car between 4-second updates.

## Deep Dive 5: Pricing and Surge

- ETA and route from a maps/routing service (graph shortest path – Dijkstra/A* with contraction hierarchies, plus live traffic).
- Fare = base + per-km + per-min, × surge.
- **Surge**: stream processing over location and request events computes demand/supply ratio per cell every ~1 minute; multiplier stored per cell. Quotes are locked with a `quote_id` valid for a few minutes so the rider pays what they saw.

## Bottlenecks and Scaling

| Concern | Mitigation |
|---|---|
| 1.25M location writes/s | In-memory geo index sharded by region; no durable write per update; history via Kafka batch |
| Dense areas (airport, stadium) | Finer cell resolution; queue-based pickup zones |
| Region failure | Replicate in-memory index state from Kafka; drivers resend location on reconnect within seconds |
| Double assignment | Atomic driver lock + conditional trip updates |
| Duplicate trip requests | Idempotency key on POST /trips |
| Payment failures | Async payment after trip with retries; saga to handle failures |

## Trade-offs

| Decision | Option A | Option B | Choice |
|---|---|---|---|
| Location store | Durable DB per update | In-memory index + stream to history | In-memory + stream |
| Geo index | Geohash: simple | Quadtree / H3: density-aware, uniform | H3 cells (geohash acceptable) |
| Matching | Greedy nearest | Batched global optimization | Greedy first, batch in dense cities |
| Trip consistency | Eventual | Strong with optimistic locking | Strong |
| Driver comms | Polling | WebSocket push | WebSocket |
| Sharding | By user | By city / region | By region for real-time; trips by trip_id |

## Interview Questions

**Q: How do you find the nearest drivers efficiently?**
Index driver locations in geospatial cells (geohash, quadtree, H3). Look up the rider's cell and neighbours, then filter by exact distance and availability, rank by ETA.

**Q: How do you prevent assigning one driver to two riders?**
An atomic lock or conditional update on the driver's status; only the first transition from available to offered succeeds.

**Q: Why not write every location update to a database?**
1M+ writes/s of data that's obsolete in 4 seconds. Keep the latest position in memory and stream history asynchronously for analytics and disputes.

**Q: How would you shard this system?**
By geography: real-time services (location, matching, surge) are partitioned by city/region because interactions are local. Durable trip records are sharded by trip_id.

## Key Takeaways

- Two very different workloads: a write-heavy ephemeral location firehose and a low-volume strongly consistent trip workflow.
- Geospatial cells (geohash/quadtree/H3) make nearby searches cheap.
- Matching must lock drivers atomically and handle timeouts.
- Model trips as a state machine with optimistic concurrency and events.
- Shard real-time components by region; interactions are local.
