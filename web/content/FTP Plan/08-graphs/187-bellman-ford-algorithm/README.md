---
title: "Bellman-Ford algorithm"
number: 187
slug: 187-bellman-ford-algorithm
level: Intermediate
difficulty: Medium
patterns: [bellman-ford, shortest-path, negative-cycle]
link: https://www.geeksforgeeks.org/problems/distance-from-the-source-bellman-ford-algorithm/1
---

## Problem

Given a **directed** weighted graph with `V` vertices as an edge list (weights may be **negative**)
and a source `src`, return the shortest distance from `src` to every vertex. Unreachable vertices get
`1e8`. If the graph has a **negative cycle** reachable from `src`, return `[-1]`.

- **Input:** `V`, `edges = [(u, v, w), ...]`, `src`
- **Output:** `dist` vector, or `[-1]`

## Example

```text
Input:  V = 5, src = 0
        edges = (0,1,-1) (0,2,4) (1,2,3) (1,3,2) (1,4,2) (3,2,5) (3,1,1) (4,3,-3)
Output: [0, -1, 2, -2, 1]

Input:  V = 3, src = 0, edges = (0,1,1) (1,2,-1) (2,1,-1)
Output: [-1]     (1 -> 2 -> 1 has total weight -2)
```

## Approach

A shortest path without cycles uses at most `V-1` edges. If we relax **every edge** once, all
shortest paths with 1 edge are correct; after `k` rounds, all paths with up to `k` edges are correct.
So `V-1` rounds are enough. If a **V-th** round still improves something, distances can keep
dropping forever: a negative cycle.

1. `dist[] = INF`, `dist[src] = 0`.
2. Repeat `V-1` times: for each edge `(u, v, w)`, if `dist[u] != INF` and `dist[u] + w < dist[v]`, update.
   Stop early if a round changes nothing.
3. One more pass: if any edge still relaxes, return `[-1]`.
4. Replace INF with `1e8` and return.

Dijkstra is faster (O(E log V)) but breaks with negative weights; Bellman-Ford handles them.

## Dry Run

Example 1, edges relaxed in the listed order:

| Round | dist after (0..4) | Changes |
|---|---|---|
| start | [0,∞,∞,∞,∞] | |
| 1 | [0,-1,2,-2,1] | 1:-1, 2:4→2, 3:1, 4:1, then 3:1→-2 via 4 |
| 2 | [0,-1,2,-2,1] | none, stop early |
| check | no edge relaxes | no negative cycle |

## Complexity

- **Time:** O(V·E), `V-1` rounds over all edges.
- **Space:** O(V), the distance array.

## Edge Cases

- `dist[u] == INF`: skip, or `INF + negative` creates fake improvements.
- Negative cycle **not reachable** from `src` does not affect the answer (and is not reported).
- Undirected graph with a negative edge is itself a negative cycle (`u-v-u`).
- Early exit when a round makes no change.

## Tips & Tricks

- Negative weights, or "detect negative cycle" / "arbitrage", means Bellman-Ford.
- "At most K edges / stops" means run exactly `K` rounds, relaxing from a **copy** of the previous round.
- Remember "V-1 rounds because a simple path has at most V-1 edges".
- Common mistake: checking `dist[u] + w` with `dist[u] == INF` (overflow / wrong relax).

## Interview Follow-ups

- Cheapest Flights Within K Stops (LC 787): K+1 rounds with a copied dist array.
- Print the negative cycle (track parents, walk back V times from the relaxed vertex).
- SPFA: queue-based optimisation, usually faster in practice.
