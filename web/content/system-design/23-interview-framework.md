---
title: The 45-Minute System Design Interview
slug: interview-framework
order: 23
section: Interview Playbook
summary: A minute-by-minute framework for system design interviews – requirements, estimates, API, data model, high-level design, deep dives, and bottlenecks – with a checklist, phrases to use, and common mistakes.
---

## What Interviewers Evaluate

| Signal | What it looks like |
|---|---|
| Problem navigation | You scope the problem, ask good questions, and drive the conversation |
| Solution design | A coherent, working architecture that meets the requirements |
| Technical depth | You can go deep on 1-2 components (data model, algorithms, protocols) |
| Trade-off reasoning | You compare options and justify choices with requirements and numbers |
| Communication | Clear structure, diagrams, checking in with the interviewer |

Level matters: junior/mid candidates are expected to produce a sound design with guidance; senior candidates drive the whole session and proactively find bottlenecks; staff candidates also discuss evolution, operations, and organizational trade-offs.

## The Timeline

```mermaid
flowchart LR
    A["0-5 min: Requirements"] --> B["5-10 min: Estimates"]
    B --> C["10-15 min: API and data model"]
    C --> D["15-25 min: High-level design"]
    D --> E["25-40 min: Deep dives"]
    E --> F["40-45 min: Bottlenecks and wrap-up"]
```

| Phase | Minutes | Goal | Output on the whiteboard |
|---|---|---|---|
| Requirements | 0-5 | Agree on scope | 3-5 functional, 3-5 non-functional bullets |
| Estimation | 5-10 | Understand scale | QPS (avg/peak), storage, bandwidth, read:write |
| API | 10-13 | Define the contract | 3-6 endpoint signatures |
| Data model | 13-15 | Entities and access patterns | Tables/keys, choice of store |
| High-level design | 15-25 | End-to-end working system | Diagram with 5-10 boxes, walk through main flows |
| Deep dives | 25-40 | Show depth | 2 components examined in detail |
| Bottlenecks & wrap-up | 40-45 | Robustness | Failure modes, scaling, monitoring, future work |

## Phase 1: Requirements (0-5 min)

Questions to ask:

- **Users and scale**: How many DAU? Growth expected? Global or single region?
- **Core features**: What are the 2-3 must-have features? What's explicitly out of scope?
- **Access patterns**: Read-heavy or write-heavy? Real-time needs?
- **Consistency**: Can data be stale? Which operations must be strongly consistent?
- **Latency / availability**: Targets? What matters more for this product?
- **Clients**: Mobile, web, third-party API?

Example for "Design a ride-sharing app":

```text
Functional:   request ride, match driver, live tracking, trip lifecycle, payment (light)
Out of scope: driver onboarding, ratings, scheduled rides
Non-func:     match < 5 s, location freshness < 5 s, never double-assign a driver,
              99.99% availability, 5M concurrent drivers
```

## Phase 2: Back-of-the-Envelope Estimates (5-10 min)

Keep it fast and round aggressively. Say the conclusion out loud.

```text
"5M drivers sending location every 4 s is ~1.25M writes/s.
 That's too many for a disk-based DB per update, so I'll keep current
 locations in memory and stream history asynchronously."
```

Always estimate: QPS (average and peak), storage over time (× replication), bandwidth if media is involved, and cache size if read-heavy. Ask the interviewer if they want detailed numbers – some prefer to skip to design.

## Phase 3: API and Data Model (10-15 min)

```text
POST /v1/trips   { pickup, dropoff, quote_id }   Idempotency-Key -> { trip_id, status }
GET  /v1/trips/{id}
WS   driver location updates, ride offers
```

Then entities and the main access pattern for each, which drive the store choice:

```text
trips:            by trip_id, strong consistency           -> sharded SQL
driver_location:  by geo cell, 1M writes/s, ephemeral      -> in-memory geo index
location_history: append-only, analytics                   -> Kafka -> object storage
```

## Phase 4: High-Level Design (15-25 min)

1. Draw clients, edge (CDN/LB/gateway), services, data stores, queues.
2. **Walk through each core flow** end to end ("A rider requests a ride: the request hits the gateway, then trip service creates a record ...").
3. Make sure every functional requirement is served by some path on the diagram.
4. Keep it simple; resist adding components without a reason.

Template diagram most designs start from:

```mermaid
flowchart LR
    CL["Clients"] --> CDN["CDN"]
    CL --> LB["Load balancer or API gateway"]
    LB --> S1["Service A"]
    LB --> S2["Service B"]
    S1 --> CA[("Cache")]
    S1 --> DB1[("Primary store")]
    S2 --> DB2[("Secondary store")]
    S1 --> Q["Queue or stream"]
    Q --> WK["Async workers"]
    WK --> DB2
```

## Phase 5: Deep Dives (25-40 min)

Pick (or let the interviewer pick) the **hardest, most interesting** parts. Good candidates:

| System | Natural deep dives |
|---|---|
| URL shortener | ID generation, caching hot links |
| Chat | Connection routing, ordering, offline delivery, group fan-out |
| News feed | Fan-out push vs pull, celebrity problem, ranking |
| Video streaming | Transcoding pipeline, adaptive bitrate, CDN strategy |
| Ride sharing | Geospatial index, matching without double-assignment |
| KV store | Quorums, conflict resolution, anti-entropy |
| Rate limiter | Algorithm choice, distributed atomic counters |
| Search / typeahead | Trie / inverted index, ranking, index updates |

For each deep dive: state the problem, list 2-3 options, compare in a mini trade-off table, pick one with justification tied to requirements.

## Phase 6: Bottlenecks and Wrap-up (40-45 min)

Walk the diagram and ask "what fails or saturates first at 10x?"

- Single points of failure → replication, failover.
- Hot keys / hot partitions → caching, key splitting.
- Database write limits → sharding, queues, batching.
- Cascading failures → timeouts, circuit breakers, rate limiting.
- Monitoring: key metrics and alerts (p99 latency, error rate, queue lag).
- Future work: multi-region, analytics, cost optimizations.

Finish with a 30-second summary of the design and its key trade-offs.

## Communication Toolkit

Phrases that signal structured thinking:

- "Before designing, let me clarify a few requirements..."
- "I'll assume X; let me know if you'd like a different assumption."
- "There are two main options here: A and B. A gives us ..., but costs .... Given our requirement for ..., I'd pick A."
- "Let me sanity-check this against our numbers..."
- "Which area would you like me to go deeper on?"
- "The main bottleneck at 10x would be ..., and I'd address it by ..."

## Checklist

Copy this and tick it off mentally during practice:

- [ ] Clarified functional requirements and explicitly stated what's out of scope
- [ ] Wrote down non-functional requirements with numbers (latency, availability, scale)
- [ ] Identified the read:write ratio
- [ ] Estimated QPS (avg + peak), storage, and bandwidth; drew a conclusion from each
- [ ] Defined core APIs with request/response shapes; considered idempotency and pagination
- [ ] Defined data model and chose stores based on access patterns
- [ ] Drew a high-level diagram and walked through every core flow
- [ ] Did at least two deep dives with options compared
- [ ] Addressed consistency choices per feature
- [ ] Removed single points of failure
- [ ] Discussed caching strategy and invalidation
- [ ] Discussed scaling: sharding/partition keys, hot spots
- [ ] Covered failure handling: retries, timeouts, circuit breakers, queues
- [ ] Mentioned monitoring and alerting
- [ ] Summarized trade-offs at the end

## Common Mistakes

| Mistake | Better approach |
|---|---|
| Jumping into the diagram without requirements | Spend the first 5 minutes scoping |
| Over-engineering (Kafka, microservices, multi-region for 1k users) | Size the design to the numbers |
| Spending 15 minutes on estimates | 5 minutes, round numbers, state conclusions |
| Naming technologies without explaining why | Justify every component with a requirement |
| Silent drawing | Narrate your thinking continuously |
| Only breadth, no depth | Go deep on at least two components |
| Ignoring the interviewer's hints | Treat questions as steering; adapt quickly |
| Claiming a design has no downsides | Always name the trade-off you accepted |
| Forgetting failures | Ask "what if this box dies?" for each box |
| Defensive when challenged | "Good point – let's consider that" and adjust |

## Practice Plan

1. Study the building block chapters until you can explain each in 2 minutes.
2. Do each case study in this guide on paper with a 45-minute timer *before* reading the chapter.
3. Compare your design to the chapter; note missed requirements and deep dives.
4. Do mock interviews with a peer weekly; switch roles as interviewer.
5. Keep a "trade-offs journal" – every decision you made and its alternative.

Extra prompts to practise: typeahead/autocomplete, web crawler, notification service, distributed job scheduler, ticket booking (no double booking), payment system, metrics/monitoring system, collaborative document editor, file storage and sync, leaderboard.

## Interview Questions

**Q: The interviewer says "Design Instagram" and nothing else. What's your first move?**
Clarify scope: which features (upload, feed, follow, stories?), scale (DAU), and priorities (latency, availability). Write down agreed functional and non-functional requirements before drawing.

**Q: How do you handle running out of time?**
Prioritize a complete end-to-end high-level design first, then deep dives. If time is short, verbally summarize what you would cover next (bottlenecks, monitoring).

**Q: What if you don't know a specific technology the interviewer mentions?**
Say so honestly and reason from first principles about the properties you need (e.g., "I need an append-only log with partitions and consumer offsets").

**Q: How deep should estimates be?**
Order of magnitude, and only as deep as needed to make design decisions. Always connect numbers to choices.

## Key Takeaways

- Follow the structure: requirements → estimates → API → data model → high-level → deep dives → bottlenecks.
- Spend time where the signal is: scoping and deep dives.
- Justify every component with a requirement or a number.
- Compare options explicitly and name your trade-offs.
- Communicate continuously, check in, and finish with a summary.
