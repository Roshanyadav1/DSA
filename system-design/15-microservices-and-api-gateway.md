---
title: Microservices & API Gateway
slug: microservices-and-api-gateway
order: 15
section: Building Blocks
summary: When to split a monolith, how services communicate and find each other, the role of an API gateway and service mesh, and how to handle distributed transactions with sagas.
---

## What & Why

A **microservice architecture** splits an application into small, independently deployable services, each owning one business capability and its own data.

| Monolith | Microservices |
|---|---|
| One codebase, one deploy | Many services, independent deploys |
| In-process calls (fast, reliable) | Network calls (slow, can fail) |
| One database, easy transactions | Database per service, distributed consistency |
| Simple to start, debug, test | Complex infrastructure (discovery, tracing, CI/CD) |
| Scaling = scale everything | Scale hot services independently |
| Team coordination becomes the bottleneck | Teams own services end to end |

**Microservices solve an organizational scaling problem** as much as a technical one. With 10 engineers, a well-structured **modular monolith** is usually better. With 200 engineers stepping on each other, service boundaries help.

## Decomposing a System

Split by **business capability / bounded context** (Domain-Driven Design), not by technical layer.

Example – e-commerce:

| Service | Owns | Data store |
|---|---|---|
| User | Accounts, profiles, auth | PostgreSQL |
| Catalog | Products, categories | Document DB + search index |
| Cart | Active carts | Redis |
| Order | Orders, order state machine | PostgreSQL |
| Payment | Charges, refunds | PostgreSQL (strict) |
| Inventory | Stock levels, reservations | PostgreSQL |
| Notification | Email, SMS, push | Queue + worker |

Rules: each service owns its data – **no shared database**. Other services access it only through the owning service's API or events.

## The Architecture

```mermaid
flowchart TB
    W["Web app"] --> GW["API gateway"]
    M["Mobile app"] --> GW
    GW --> US["User service"]
    GW --> CS["Catalog service"]
    GW --> OS["Order service"]
    OS --> PS["Payment service"]
    OS --> IS["Inventory service"]
    OS --> K["Event bus - Kafka"]
    K --> NS["Notification service"]
    K --> AS["Analytics"]
    US --> UDB[("User DB")]
    CS --> CDB[("Catalog DB")]
    OS --> ODB[("Order DB")]
    PS --> PDB[("Payment DB")]
    IS --> IDB[("Inventory DB")]
```

## API Gateway

A single entry point for external clients that handles cross-cutting concerns:

- **Routing** – `/orders/*` → order service.
- **Authentication** – validate JWT/OAuth tokens once at the edge.
- **Rate limiting & quotas**.
- **TLS termination**, compression, CORS.
- **Request aggregation** – one client call fans out to several services.
- **Protocol translation** – REST/JSON outside, gRPC inside.
- **Observability** – access logs, metrics, trace IDs injected.
- **Canary / A-B routing**.

Examples: Kong, AWS API Gateway, Apigee, Envoy, NGINX, Spring Cloud Gateway.

**Backend for Frontend (BFF)**: a separate gateway per client type (web BFF, mobile BFF) to tailor responses without bloating one gateway.

Risks: gateway becomes a bottleneck or a "god service" with business logic. Keep it thin; scale it horizontally.

## Service Communication

| Style | Examples | Pros | Cons |
|---|---|---|---|
| Synchronous request/response | REST, gRPC | Simple, immediate result | Temporal coupling, cascading failures, latency adds up |
| Asynchronous events | Kafka, SNS/SQS | Loose coupling, resilience, fan-out | Eventual consistency, harder debugging |

Rule of thumb: synchronous for queries that the user is waiting on; asynchronous for side effects ("order placed → send email, update analytics").

Latency budget example: if a request chains 5 sync calls each with p99 = 50 ms, your p99 is well over 250 ms. Prefer parallel calls and avoid deep chains.

## Service Discovery

Instances come and go (autoscaling, deploys). How does Order find Payment?

- **Client-side discovery**: service registry (Consul, Eureka, etcd); client picks an instance and load balances.
- **Server-side discovery**: client calls a stable name (Kubernetes Service DNS `payment.default.svc`), the platform routes it.
- **Service mesh** (Istio, Linkerd): a sidecar proxy (Envoy) next to each service handles discovery, mTLS, retries, timeouts, circuit breaking, and telemetry – without changing app code.

```mermaid
flowchart LR
    subgraph PodA["Order pod"]
        A["Order app"] --> SA["Sidecar proxy"]
    end
    subgraph PodB["Payment pod"]
        SB["Sidecar proxy"] --> B["Payment app"]
    end
    SA -->|"mTLS, retries, metrics"| SB
    CP["Mesh control plane"] -.-> SA
    CP -.-> SB
```

## Distributed Transactions: Sagas

Placing an order touches Order, Payment, and Inventory – three databases. A single ACID transaction is not available. Two-phase commit (2PC) exists but blocks on coordinator failure and couples services tightly.

A **saga** is a sequence of local transactions; if a step fails, previously completed steps are undone by **compensating actions**.

```mermaid
sequenceDiagram
    participant O as Order service
    participant I as Inventory service
    participant P as Payment service
    O->>O: create order, status PENDING
    O->>I: reserve items
    I-->>O: reserved
    O->>P: charge card
    P-->>O: payment failed
    O->>I: release reservation, compensation
    O->>O: status CANCELLED
```

| Saga style | How | Pros | Cons |
|---|---|---|---|
| **Choreography** | Services react to each other's events | No central coordinator | Hard to follow the flow; cyclic dependencies |
| **Orchestration** | A coordinator (workflow engine like Temporal) tells each service what to do | Explicit flow, easier to monitor | Coordinator is extra infrastructure |

Sagas give eventual consistency; design the UX around intermediate states ("Order pending payment").

## Other Essential Patterns

| Pattern | Purpose |
|---|---|
| Database per service | Independent evolution and scaling |
| Transactional outbox | Reliable event publishing |
| CQRS | Separate read models (e.g., search view composed from many services' events) |
| Strangler fig | Migrate a monolith gradually by routing endpoints to new services one at a time |
| Circuit breaker, bulkhead, timeout | Contain failures (see Observability & Reliability) |
| API versioning and contract tests | Independent deploys without breaking consumers |

## Common Pitfalls

- **Distributed monolith**: services that must be deployed together or share a DB.
- Too fine-grained services ("nanoservices") – network overhead without benefits.
- Chatty synchronous chains causing latency and cascading failures.
- No distributed tracing → impossible debugging.
- Ignoring data consistency across services.

## Interview Questions

**Q: When would you NOT use microservices?**
Small teams, early products with unclear domain boundaries, or low scale. A modular monolith gives most of the benefits with far less operational cost.

**Q: What does an API gateway do?**
It is the single entry point that handles routing, authentication, rate limiting, TLS, request aggregation, protocol translation, and observability for external traffic.

**Q: How do you maintain consistency across services without distributed transactions?**
Sagas with compensating actions, the outbox pattern for reliable events, idempotent consumers, and designing for eventual consistency.

**Q: Service mesh vs API gateway?**
Gateway handles north-south traffic (external clients to services). Mesh handles east-west traffic (service to service) via sidecars providing mTLS, retries, and telemetry.

## Key Takeaways

- Microservices trade operational complexity for team autonomy and independent scaling.
- Split by business capability; each service owns its data.
- The API gateway centralizes edge concerns; keep business logic out of it.
- Prefer async events for side effects; keep synchronous call chains shallow.
- Use sagas (with compensations) instead of distributed transactions.
