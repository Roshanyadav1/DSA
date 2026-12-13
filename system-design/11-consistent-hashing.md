---
title: Consistent Hashing
slug: consistent-hashing
order: 11
section: Building Blocks
summary: Why hash mod N breaks when servers change, how a hash ring with virtual nodes moves only a small fraction of keys, and where it is used in real systems.
---

## What & Why

You have `N` cache servers and want to decide which server holds key `k`. The naive way:

```text
server = hash(k) mod N
```

This works until `N` changes. Going from 4 to 5 servers changes the result for about **80%** of keys (`1 - 1/5` in general `N/(N+1)` of keys move). For a cache, that means a near-total miss storm hitting the database.

**Consistent hashing** maps both servers and keys onto the same circular hash space, so adding or removing a server only moves the keys in its neighbourhood – about `1/N` of all keys.

## The Hash Ring

1. Hash space is `0 .. 2^32 - 1`, wrapped into a circle.
2. Hash each server (e.g., `hash("cache-A")`) to a position on the ring.
3. Hash each key to a position; walk **clockwise** to the first server – that server owns the key.

```mermaid
flowchart LR
    K1["key user:17"] -->|"clockwise"| A["Server A at 1000"]
    K2["key cart:9"] -->|"clockwise"| B["Server B at 4000"]
    K3["key post:3"] -->|"clockwise"| C["Server C at 7000"]
    A --- B
    B --- C
    C ---|"wraps to"| A
```

```text
Ring positions (0..9999):
  Server A = 1000, Server B = 4000, Server C = 7000
  key hash 500   -> A (first server clockwise from 500 is A at 1000)
  key hash 2500  -> B
  key hash 6000  -> C
  key hash 8500  -> A (wraps around)
```

### Adding a Server

Add Server D at 5500. Only keys in the range (4000, 5500] move – from C to D. Everything else stays.

### Removing a Server

Remove B. Only B's keys (1000, 4000] move to the next server clockwise (C).

## Virtual Nodes

With few physical servers, random positions give **uneven arcs**: one server might own 50% of the ring. And when a server dies, its entire load lands on a single neighbour.

Solution: each physical server is placed at many points (e.g., 100-256 **virtual nodes**): `hash("A#0")`, `hash("A#1")`, ...

Benefits:

- Load is spread evenly (standard deviation drops as vnodes increase).
- When a server leaves, its load spreads across *many* servers.
- Heterogeneous hardware: give a bigger server more vnodes (weighting).

## Implementation

A sorted map from ring position → server. Lookup = binary search for the first position ≥ hash(key), wrapping to the start.

```cpp
#include <bits/stdc++.h>
using namespace std;

class ConsistentHashRing {
    map<uint32_t, string> ring;   // position -> physical server
    int vnodes;
    uint32_t h(const string& s) const { return (uint32_t)std::hash<string>{}(s); }
public:
    explicit ConsistentHashRing(int v) : vnodes(v) {}
    void addServer(const string& s) {
        for (int i = 0; i < vnodes; ++i) ring[h(s + "#" + to_string(i))] = s;
    }
    void removeServer(const string& s) {
        for (int i = 0; i < vnodes; ++i) ring.erase(h(s + "#" + to_string(i)));
    }
    string getServer(const string& key) const {
        if (ring.empty()) return "";
        auto it = ring.lower_bound(h(key));   // first vnode clockwise, O(log V)
        if (it == ring.end()) it = ring.begin();  // wrap around
        return it->second;
    }
};
```

Complexity: lookup `O(log(N × V))`, add/remove server `O(V log(N × V))`.

This is a nice DSA link: it is just **binary search on a sorted array/tree**.

## Replication on the Ring

To store `R` copies, walk clockwise and pick the next `R` **distinct physical** servers (skip vnodes belonging to a server already chosen). This is the **preference list** used by Dynamo and Cassandra.

## Where It's Used

| System | Use |
|---|---|
| Amazon Dynamo, Cassandra, Riak | Partitioning and replication of data |
| Memcached clients (ketama) | Choosing cache server |
| Discord, chat systems | Routing users/guilds to servers |
| Load balancers (Maglev, Envoy ring hash) | Session affinity with minimal disruption |
| CDNs | Mapping URLs to cache nodes within a PoP |

## Alternatives

| Technique | Idea | Notes |
|---|---|---|
| **Rendezvous (HRW) hashing** | For each key, score every server `hash(key, server)`, pick the max | Simple, no ring; O(N) per lookup |
| **Jump consistent hash** | Arithmetic function from key to bucket `0..N-1` | O(log N), no memory, but only supports adding/removing the last bucket |
| **Maglev hashing** | Precomputed lookup table | Very fast, near-perfect balance; used in Google's LB |
| **Fixed partitions** | e.g. 1,024 slots mapped to nodes (Redis Cluster uses 16,384 slots) | Simple rebalancing by moving slots |

## Common Pitfalls

- Too few virtual nodes → uneven load.
- Hot keys are not solved by consistent hashing – it balances *keys*, not *traffic per key*.
- Using a weak hash function → clustering on the ring.
- Forgetting to skip duplicate physical nodes when picking replicas.

## Interview Questions

**Q: Why not use hash(key) mod N?**
When N changes, almost every key maps to a different server, causing mass cache misses or massive data movement. Consistent hashing moves only about 1/N of the keys.

**Q: What problem do virtual nodes solve?**
Uneven distribution of the ring among few servers, and concentrated load on one neighbour when a server fails. Vnodes spread ownership into many small arcs.

**Q: How do you find which server owns a key efficiently?**
Keep vnode positions in a sorted structure and binary search for the first position ≥ hash(key), wrapping to the beginning.

**Q: Does consistent hashing solve hot keys?**
No. One extremely popular key still maps to one server. Use replication of hot keys, local caching, or key salting.

## Key Takeaways

- `hash mod N` reshuffles almost everything when N changes; consistent hashing moves ~1/N.
- Keys go to the first server clockwise on the ring.
- Virtual nodes give even distribution and graceful failure handling.
- Lookup is binary search over a sorted ring.
- Used everywhere: Dynamo, Cassandra, cache clients, load balancers.
