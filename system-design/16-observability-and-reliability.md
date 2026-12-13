---
title: Observability & Reliability
slug: observability-and-reliability
order: 16
section: Building Blocks
summary: Metrics, logs, and traces for understanding production systems, SLIs/SLOs and error budgets, and resilience patterns like timeouts, retries with backoff, circuit breakers, and bulkheads.
---

## What & Why

Distributed systems fail in partial, surprising ways. **Observability** lets you understand what is happening inside from the outside; **reliability patterns** keep a local failure from becoming a global outage.

## The Three Pillars of Observability

| Pillar | What | Example | Tools |
|---|---|---|---|
| **Metrics** | Numeric time series, cheap to store and aggregate | `http_requests_total{status="500"}`, p99 latency | Prometheus, Datadog, CloudWatch |
| **Logs** | Discrete events with context | `{"level":"error","order_id":9,"msg":"payment declined"}` | ELK, Loki, Splunk |
| **Traces** | The path of one request across services, with timings per span | Gateway 2 ms → Order 15 ms → Payment 180 ms | Jaeger, Zipkin, OpenTelemetry, Tempo |

```mermaid
flowchart LR
    S1["Service A"] --> OT["OpenTelemetry collector"]
    S2["Service B"] --> OT
    S3["Service C"] --> OT
    OT --> M["Metrics store"]
    OT --> L["Log store"]
    OT --> T["Trace store"]
    M --> D["Dashboards and alerts"]
    L --> D
    T --> D
```

### What to Measure

**RED method** (for request-driven services):

- **R**ate – requests per second
- **E**rrors – failed requests per second
- **D**uration – latency distribution (p50, p95, p99)

**USE method** (for resources like CPU, disk, connection pools):

- **U**tilization, **S**aturation (queue length), **E**rrors

**Four golden signals** (Google SRE): latency, traffic, errors, saturation.

### Logging Best Practices

- Structured (JSON) logs with consistent fields.
- Include a **correlation / trace ID** in every log line so you can join logs across services.
- Log levels; sample high-volume debug logs.
- Never log secrets or raw PII.

### Distributed Tracing

Each request gets a trace ID at the edge; each service creates a span and propagates context via headers (W3C `traceparent`). A trace waterfall shows immediately which hop is slow.

## SLIs, SLOs, SLAs, and Error Budgets

| Term | Definition | Example |
|---|---|---|
| SLI (indicator) | A measured metric of user experience | % of requests served < 300 ms with non-5xx |
| SLO (objective) | Internal target for an SLI | 99.9% over 30 days |
| SLA (agreement) | External contract with penalties | 99.5% or customer gets credits |
| Error budget | 100% − SLO | 0.1% of 30 days ≈ 43 minutes of "badness" |

Error budgets balance velocity and reliability: if the budget is spent, freeze risky launches and invest in reliability.

**Alerting**: alert on symptoms users feel (SLO burn rate), not on every CPU spike. Every page should be actionable.

## Reliability Patterns

### Timeouts

Every network call needs a timeout. Without one, a slow dependency ties up threads until the caller dies too. Set timeouts from the downstream's p99 plus margin, and propagate **deadlines** (if the user's request has 500 ms left, don't make a 2 s call).

### Retries with Exponential Backoff and Jitter

```text
attempt 1: fail -> wait random(0, 100 ms)
attempt 2: fail -> wait random(0, 200 ms)
attempt 3: fail -> wait random(0, 400 ms)
give up after 3-5 attempts or when deadline is reached
```

- Retry only **transient** errors (timeouts, 503, connection reset) – not 400s.
- Retry only **idempotent** operations (or use idempotency keys).
- **Jitter** prevents synchronized retry waves.
- **Retry budgets**: cap retries at ~10% of traffic, and retry at only one layer, to avoid **retry storms** (3 layers × 3 retries = 27x load).

### Circuit Breaker

Stops calling a failing dependency for a while, failing fast instead of piling up.

```mermaid
stateDiagram-v2
    [*] --> Closed
    Closed --> Open: failure rate above threshold
    Open --> HalfOpen: after cool-down timeout
    HalfOpen --> Closed: trial requests succeed
    HalfOpen --> Open: trial request fails
```

- **Closed**: requests flow; failures counted.
- **Open**: requests fail immediately (or return a fallback) for e.g. 30 s.
- **Half-open**: allow a few trial requests; success closes, failure reopens.

Libraries: Resilience4j, Polly, Envoy outlier detection.

### Bulkheads

Isolate resources so one failing dependency can't exhaust everything – e.g., separate thread/connection pools per downstream. If the recommendation service hangs, only its 20-thread pool is stuck; checkout still works.

### Fallbacks & Graceful Degradation

- Show cached or default recommendations if the recommender is down.
- Hide non-critical widgets.
- Serve stale data from CDN (`stale-if-error`).
- Read-only mode during DB failover.

### Load Shedding & Back-pressure

When overloaded, reject low-priority requests early (return 503) rather than slow everything down. Prioritize: checkout > browsing > analytics.

### Health Checks & Self-healing

Liveness/readiness probes, auto-restart, autoscaling, and automated failover.

## Redundancy and Disaster Recovery

| Strategy | RTO (time to recover) | RPO (data loss) | Cost |
|---|---|---|---|
| Backup and restore | Hours | Hours | Low |
| Pilot light | 10s of minutes | Minutes | Medium |
| Warm standby | Minutes | Seconds | Higher |
| Multi-region active-active | Near zero | Near zero | Highest |

Eliminate single points of failure at every layer: multiple AZs, replicated DBs, redundant LBs, multiple regions for critical services.

## Practices

- **Chaos engineering** – deliberately kill instances or inject latency (Chaos Monkey) to verify resilience.
- **Game days** – practice incident response.
- **Blameless postmortems** – focus on systemic fixes.
- **Progressive delivery** – canary releases, feature flags, automatic rollback on SLO regression.

## Common Pitfalls

- No timeouts (or default 60 s timeouts) on network calls.
- Retrying non-idempotent operations or retrying at every layer.
- Alerting on causes rather than user-facing symptoms → alert fatigue.
- Health checks that depend on all downstreams → cascading ejections.
- Logs without request IDs.

## Interview Questions

**Q: A downstream service becomes slow. What happens to your service, and how do you protect it?**
Threads and connections pile up waiting, latency rises, and your service may fall over (cascading failure). Protect with tight timeouts, circuit breakers, bulkheads, fallbacks, and load shedding.

**Q: Why add jitter to exponential backoff?**
Without jitter, clients that failed together retry together, creating synchronized load spikes that keep the service down.

**Q: What's an error budget and how is it used?**
The allowed unreliability implied by the SLO (e.g., 0.1%). If it's being consumed too fast, the team slows feature releases and prioritizes reliability work.

**Q: Metrics vs logs vs traces?**
Metrics tell you *that* something is wrong (cheap, aggregated). Traces tell you *where* in the request path. Logs tell you *why* with detailed context.

## Key Takeaways

- Metrics, logs, and traces answer "is it broken", "why", and "where".
- Define SLOs on user-facing SLIs; manage with error budgets; alert on symptoms.
- Every remote call needs a timeout; retries need backoff, jitter, idempotency, and budgets.
- Circuit breakers and bulkheads stop cascading failures.
- Design for graceful degradation and practice failure.
