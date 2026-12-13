---
title: Rate Limiting
slug: rate-limiting
order: 14
section: Building Blocks
summary: Why and where to rate limit, the main algorithms (token bucket, leaky bucket, fixed and sliding windows), and how to build a distributed rate limiter with Redis.
---

## What & Why

A **rate limiter** restricts how many requests a client can make in a time window, e.g., "100 requests per minute per API key".

Reasons:

- **Protect services** from overload, bugs (retry loops), and DoS.
- **Fairness** – one heavy tenant shouldn't starve others.
- **Cost control** – expensive downstream calls (SMS, LLMs, third-party APIs).
- **Security** – slow down brute-force login and credential stuffing.
- **Monetization** – tiered plans (free: 1k/day, pro: 100k/day).

## Where to Put It

```mermaid
flowchart LR
    C["Client"] --> E["Edge or CDN: IP limits, DDoS"]
    E --> G["API gateway: per key or user limits"]
    G --> S["Service: per endpoint or tenant limits"]
    S --> D["Downstream: concurrency limits"]
```

| Location | Pros | Cons |
|---|---|---|
| Client-side | Saves network | Untrusted, easily bypassed |
| Edge / CDN / WAF | Stops abuse earliest | Coarse (IP-based) |
| API gateway | Central, consistent policy | Needs shared state across gateway nodes |
| In service | Fine-grained, business-aware | Duplicated logic |

## Algorithms

### 1. Token Bucket (most common)

A bucket holds up to `capacity` tokens; tokens are added at `refill_rate` per second. Each request takes one token; if empty, reject.

```text
capacity = 10, refill = 1 token/s
t=0   burst of 10 requests -> all allowed, bucket = 0
t=0   11th request           -> rejected (429)
t=5   bucket = 5             -> next 5 allowed
```

```cpp
struct TokenBucket {
    double capacity, tokens, refillPerSec;
    double lastTs;  // seconds
    bool allow(double now) {
        tokens = std::min(capacity, tokens + (now - lastTs) * refillPerSec);  // lazy refill
        lastTs = now;
        if (tokens >= 1) { tokens -= 1; return true; }
        return false;
    }
};
```

- Allows **bursts** up to capacity, smooth average rate.
- O(1) memory per key (two numbers). Used by AWS, Stripe.

### 2. Leaky Bucket

Requests enter a FIFO queue drained at a constant rate; if the queue is full, drop.

- Produces a perfectly **smooth output rate** – good for protecting a fragile downstream.
- Bursts are delayed rather than served; adds latency.

### 3. Fixed Window Counter

Counter per key per window (`user42:2026-01-05T10:01`). Increment; reject if > limit.

- Very simple, O(1).
- **Boundary problem**: 100 requests at 10:00:59 and 100 at 10:01:00 → 200 in two seconds.

### 4. Sliding Window Log

Store timestamps of each request (Redis sorted set). On request: drop timestamps older than window, count remaining.

- Exact.
- Memory O(limit) per key – expensive for large limits.

### 5. Sliding Window Counter (hybrid)

Weighted estimate from current and previous fixed windows:

```text
estimate = curr_count + prev_count × (1 - elapsed_in_curr / window)
limit 100/min, prev window = 80, current = 30, 15 s into current window
estimate = 30 + 80 × (1 - 15/60) = 30 + 60 = 90  -> allowed
```

- O(1) memory, smooths the boundary problem; small approximation error. Used by Cloudflare.

### Comparison

| Algorithm | Memory | Burst handling | Accuracy | Complexity |
|---|---|---|---|---|
| Token bucket | O(1) | Allows controlled bursts | Good | Low |
| Leaky bucket | O(queue) | Smooths bursts | Good | Low |
| Fixed window | O(1) | 2x burst at boundary | Low at edges | Lowest |
| Sliding log | O(n) | Exact | Exact | Medium |
| Sliding counter | O(1) | Good approximation | High | Low |

## Distributed Rate Limiting

With 50 gateway nodes, per-node counters allow 50x the limit. Options:

1. **Central store (Redis)** – all nodes check and update the same counter.
2. **Local limits** – each node enforces `limit / N` (approximate, no network hop; breaks with uneven load).
3. **Hybrid** – local token buckets that periodically sync with a central store.

### Redis Implementation (atomic)

Race condition: two nodes read count = 99, both increment → 101 allowed. Use atomic ops or a Lua script:

```text
-- token bucket in Redis Lua (runs atomically)
local tokens = tonumber(redis.call("HGET", KEYS[1], "tokens") or ARGV[1])
local ts     = tonumber(redis.call("HGET", KEYS[1], "ts") or ARGV[3])
local now, cap, rate = tonumber(ARGV[3]), tonumber(ARGV[1]), tonumber(ARGV[2])
tokens = math.min(cap, tokens + (now - ts) * rate)
local allowed = 0
if tokens >= 1 then tokens = tokens - 1; allowed = 1 end
redis.call("HSET", KEYS[1], "tokens", tokens, "ts", now)
redis.call("EXPIRE", KEYS[1], 3600)
return allowed
```

Fixed window is even simpler: `INCR key` then `EXPIRE key 60` if the result is 1.

```mermaid
sequenceDiagram
    participant C as Client
    participant G as Gateway
    participant R as Redis
    participant S as Service
    C->>G: GET /api/orders
    G->>R: EVAL token_bucket key=apikey_123
    R-->>G: allowed = 1, remaining = 41
    G->>S: forward request
    S-->>G: 200
    G-->>C: 200 with X-RateLimit-Remaining 41
```

### Failure Handling

If Redis is down: **fail open** (allow traffic, risk overload) or **fail closed** (reject, risk outage). Most choose fail open with local fallback limits.

## Response Headers

```text
HTTP/1.1 429 Too Many Requests
Retry-After: 30
X-RateLimit-Limit: 100
X-RateLimit-Remaining: 0
X-RateLimit-Reset: 1767607260
```

## Rule Configuration Example

```text
- key: api_key, endpoint: "POST /v1/messages", limit: 20/s, burst: 40
- key: user_id, endpoint: "POST /login",       limit: 5/min
- key: ip,      endpoint: "*",                 limit: 1000/min
- key: tenant,  plan: free,                    limit: 10000/day
```

Rules stored in config service, cached in each gateway, hot-reloaded.

## Common Pitfalls

- Limiting only by IP (NAT and mobile carriers share IPs; attackers rotate IPs).
- Non-atomic read-modify-write in Redis.
- Forgetting `Retry-After`, causing clients to hammer immediately.
- Rate limiter adding significant latency (keep it < 1-2 ms; co-locate Redis).
- Clients retrying without exponential backoff and jitter.

## Interview Questions

**Q: Token bucket vs leaky bucket?**
Token bucket allows bursts up to bucket capacity while enforcing an average rate. Leaky bucket enforces a constant output rate, queueing or dropping bursts. Token bucket is better for user-facing APIs; leaky bucket for smoothing traffic to fragile downstreams.

**Q: What's wrong with the fixed window algorithm?**
Bursts at window boundaries can allow up to 2x the limit in a short period.

**Q: How do you rate limit across many servers?**
Use a shared store like Redis with atomic Lua scripts, keyed by client and window; or approximate with local limits that sync periodically.

**Q: What should happen if the rate limiter's datastore fails?**
Usually fail open with a conservative local in-memory limit, and alert. For security-critical limits (login attempts), fail closed.

## Key Takeaways

- Rate limiting protects availability, fairness, cost, and security.
- Token bucket is the default: O(1), bursty but bounded.
- Sliding window counter fixes fixed-window boundary bursts with O(1) memory.
- Distributed limits need atomic operations in a shared store.
- Communicate limits with 429 and Retry-After; clients should back off with jitter.
