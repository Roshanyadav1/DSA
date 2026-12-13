---
title: Load Balancing
slug: load-balancing
order: 7
section: Building Blocks
summary: How load balancers spread traffic across servers, L4 vs L7 balancing, the main algorithms, health checks, and how to avoid the balancer itself becoming a single point of failure.
---

## What & Why

A **load balancer (LB)** sits in front of a pool of servers and distributes incoming requests among them. It enables horizontal scaling, hides failed servers, and allows zero-downtime deploys.

Analogy: the host at a busy restaurant who seats each new party at the table of whichever waiter currently has the fewest customers.

```mermaid
flowchart LR
    C1["Client"] --> LB["Load balancer"]
    C2["Client"] --> LB
    C3["Client"] --> LB
    LB --> S1["Server 1"]
    LB --> S2["Server 2"]
    LB --> S3["Server 3"]
    LB -.->|"health checks"| S1
```

## L4 vs L7 Load Balancing

| | Layer 4 (Transport) | Layer 7 (Application) |
|---|---|---|
| Sees | IP, port, TCP/UDP | HTTP method, path, headers, cookies |
| Routing decisions | Per connection | Per request |
| Speed | Very fast, low CPU | Slower (parses HTTP, terminates TLS) |
| Features | Simple forwarding, NAT, DSR | Path routing, header rewrite, auth, compression, caching, retries |
| Examples | AWS NLB, LVS, Maglev | Nginx, HAProxy, Envoy, AWS ALB |
| Use when | Raw TCP, gaming, extreme throughput | Microservices, HTTP APIs, canary routing |

Example L7 rule: `/api/payments/*` → payments service, `/static/*` → CDN origin, header `X-Canary: 1` → canary pool.

## Load Balancing Algorithms

| Algorithm | How it works | Good for | Weakness |
|---|---|---|---|
| **Round robin** | Next server in rotation | Identical servers, uniform requests | Ignores current load |
| **Weighted round robin** | Servers get turns proportional to weight | Mixed instance sizes | Static weights |
| **Least connections** | Pick server with fewest active connections | Long-lived or variable requests | Needs connection tracking |
| **Least response time** | Fewest connections + lowest latency | Heterogeneous performance | More state |
| **IP hash / consistent hash** | Hash client IP or key → server | Session affinity, cache locality | Uneven if keys are skewed |
| **Random** | Pick at random | Simple, stateless LBs | Variance at low volume |
| **Power of two choices** | Pick 2 random servers, choose the less loaded | Large clusters, distributed LBs | Slight overhead |

**Power of two choices** is worth remembering: it gets close to least-connections quality without global state, so many LB instances can make good decisions independently.

## Health Checks

- **Active**: LB calls `GET /healthz` every 5 s; 3 failures → remove; 2 successes → re-add.
- **Passive**: LB watches real traffic; too many 5xx or timeouts → eject (outlier detection in Envoy).

Make health endpoints meaningful but cheap: check that the process can serve, not that every downstream dependency is up (otherwise one DB blip ejects your whole fleet).

Use separate **liveness** (is the process alive?) and **readiness** (can it accept traffic now?) checks. During startup and shutdown, readiness is false.

## Session Persistence (Sticky Sessions)

The LB routes a given client to the same server via a cookie or IP hash. Needed for stateful apps (WebSocket servers, legacy session-in-memory apps). Downsides: uneven load, lost sessions on server failure. Prefer stateless servers with sessions in Redis.

## TLS Termination

| Option | Pros | Cons |
|---|---|---|
| Terminate at LB | Offloads crypto, enables L7 routing, central cert management | Traffic to backend is plaintext unless re-encrypted |
| TLS passthrough (L4) | End-to-end encryption | No L7 features at LB |
| Terminate + re-encrypt (mTLS to backend) | Secure and L7-capable | More CPU |

## Avoiding the LB as a Single Point of Failure

```mermaid
flowchart TB
    DNS["DNS with multiple A records or anycast"] --> LB1["LB active"]
    DNS --> LB2["LB standby"]
    LB1 <-->|"heartbeat, VRRP"| LB2
    LB1 --> P["Server pool"]
    LB2 --> P
```

- **Active-passive** pair with a floating virtual IP (keepalived / VRRP).
- **Active-active** with DNS or anycast spreading traffic across LBs.
- Managed cloud LBs (ALB, GCP LB) are already distributed and highly available.

## Layers of Load Balancing in a Real System

1. **Global**: DNS / anycast → nearest region.
2. **Regional edge**: L4 LB (NLB, Maglev) → fleet of L7 proxies.
3. **L7 proxies / API gateway**: route by path to services.
4. **Service-to-service**: client-side LB (gRPC, service mesh sidecars like Envoy).

## Graceful Deploys with an LB

1. Mark instance not-ready → LB stops sending new requests.
2. Drain in-flight requests (connection draining, e.g., 30 s).
3. Stop, upgrade, start.
4. Pass readiness → LB adds it back.

Blue-green and canary deploys are just LB weight changes.

## Common Pitfalls

- Health check that hits the database → cascading ejection when DB is slow.
- Round robin with long-lived connections (WebSockets, gRPC streams) → severe imbalance; use least-connections or periodic rebalancing.
- Forgetting connection draining → dropped requests on every deploy.
- Retrying at the LB *and* the client *and* the service → retry storms.
- Single LB instance with no failover.

## Interview Questions

**Q: L4 vs L7 load balancer – when would you use each?**
L4 for raw throughput and non-HTTP protocols (it forwards TCP connections without parsing). L7 when you need request-level routing, header inspection, TLS termination, retries, or per-request balancing of HTTP/2 and gRPC.

**Q: Why might round robin perform poorly?**
Requests vary in cost and servers vary in capacity; round robin ignores both. A server stuck on slow requests keeps receiving more.

**Q: How do you load balance WebSocket connections?**
Use L4 or L7 with least-connections on the initial upgrade; connections are then pinned. Track connections per server, and on scale-out, gently rebalance by asking clients to reconnect.

**Q: How does a load balancer know a server is down?**
Active health checks (periodic probes) and passive health checks (observing errors/timeouts on real traffic), with thresholds to avoid flapping.

## Key Takeaways

- LBs enable horizontal scale, fault tolerance, and zero-downtime deploys.
- L4 is fast and protocol-agnostic; L7 is smart and HTTP-aware.
- Least-connections and power-of-two-choices beat round robin for uneven workloads.
- Health checks should be cheap and not depend on every downstream service.
- The LB itself must be redundant: active-passive, active-active, or managed.
