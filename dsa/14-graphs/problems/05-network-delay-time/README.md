---
title: Network Delay Time
slug: network-delay-time
difficulty: Medium
order: 5
patterns: [graph, dijkstra, shortest-path, heap]
companies: [Google, Amazon, Meta, Microsoft]
leetcode: https://leetcode.com/problems/network-delay-time/
visualizer: dijkstra
---

## Problem

A network has `n` nodes labelled `1..n`. `times[i] = (u, v, w)` is a **directed** edge: a signal
sent from `u` reaches `v` after `w` time units. A signal is sent from node `k`. Return the minimum
time for **all** nodes to receive it, or `-1` if some node can never receive it.

## Examples

```text
Input:  times = [[2,1,1],[2,3,1],[3,4,1]], n = 4, k = 2

          1
     2 -------> 1
     |
   1 |
     v     1
     3 -------> 4

Output: 2
Explanation: 2 -> 1 at t=1, 2 -> 3 at t=1, 3 -> 4 at t=2. Everyone has it by t=2.
```

```text
Input:  times = [[1,2,1]], n = 2, k = 1
Output: 1
```

```text
Input:  times = [[1,2,1]], n = 2, k = 2
Output: -1
Explanation: edges are directed; from 2 the signal cannot reach 1.
```

## Constraints

- `1 <= k <= n <= 100`
- `1 <= times.length <= 6000`
- `0 <= w <= 100`, all `(u, v)` pairs unique

## Intuition

Each node receives the signal at the time of its **shortest path** from `k` (the signal travels
all paths simultaneously; the fastest one arrives first). All nodes have it when the **slowest**
of those arrivals happens:

```text
answer = max over all v of shortestDist(k, v)      (or -1 if any is infinite)
```

Single-source shortest paths with **non-negative weights** → **Dijkstra**.

Dijkstra's idea: like BFS, but the "frontier" is ordered by **distance so far** instead of edge
count. A min-heap always hands us the closest not-yet-finalized node; because weights are ≥ 0,
nothing discovered later can reach it more cheaply, so its distance is final.

## Approach 1: Brute Force

**Bellman-Ford**: relax all E edges, V − 1 times.

- **Time O(V · E)** = 100 × 6000 = 6·10^5 here — actually fine for these limits, and it also handles
  negative weights. But it doesn't scale; Dijkstra is the expected answer.
- (Or Floyd-Warshall all-pairs, O(V³) — overkill for one source.)

## Approach 2: Optimal

Dijkstra with a min-heap:

1. Build `adj[u] = {(v, w), ...}` (1-indexed → size `n + 1`).
2. `dist[*] = INF`, `dist[k] = 0`; push `(0, k)` into a min-heap of `(distance, node)`.
3. While the heap is non-empty:
   1. Pop `(d, u)`. If `d > dist[u]`, it's a stale entry → skip.
   2. For each `(v, w)` in `adj[u]`: if `d + w < dist[v]`, set `dist[v] = d + w` and push `(dist[v], v)`.
4. `ans = max(dist[1..n])`; return `-1` if it is `INF`, else `ans`.

## Dry Run

Example 1 (`k = 2`), `dist` indexed 1..4:

| pop (d, u) | relax edges | dist[1..4] after | heap after |
|---|---|---|---|
| init | — | [∞, 0, ∞, ∞] | (0,2) |
| (0, 2) | 2→1: 0+1=1 ✔, 2→3: 0+1=1 ✔ | [1, 0, 1, ∞] | (1,1), (1,3) |
| (1, 1) | no outgoing edges | [1, 0, 1, ∞] | (1,3) |
| (1, 3) | 3→4: 1+1=2 ✔ | [1, 0, 1, 2] | (2,4) |
| (2, 4) | none | [1, 0, 1, 2] | — |

`max = 2` → **2**.

## Complexity

- **Time: O((V + E) log V)** — each edge relaxation may push onto the heap (O(log) each).
  More precisely O(E log E) with lazy deletion; log E ≤ 2 log V.
- **Space: O(V + E)** — adjacency list, distances, heap.

## Edge Cases

- Unreachable node → `-1` (Example 3). Directed edges matter!
- `n = 1` → answer 0 (the source already has the signal).
- Zero-weight edges (`w = 0`) — allowed; Dijkstra still works with non-negative weights.
- 1-indexed nodes → allocate `n + 1` and ignore index 0 when taking the max.

## Follow-ups & Interview Tips

- Explain the **stale-entry check** (`d > dist[u]`) — it's lazy deletion because `priority_queue`
  can't decrease keys.
- Why not BFS? Edges have different weights. Why not Dijkstra with negative weights? A finalized
  node could later be improved.
- With V ≤ 100 an O(V²) array-based Dijkstra (no heap) is also fine and simpler for dense graphs.
- **Cheapest Flights Within K Stops** — limited number of edges → Bellman-Ford with K+1 rounds.
- **Path With Minimum Effort** / **Swim in Rising Water** — Dijkstra with `max` instead of `+`.

## Related Problems

- [Cheapest Flights Within K Stops](https://leetcode.com/problems/cheapest-flights-within-k-stops/)
- [Path With Minimum Effort](https://leetcode.com/problems/path-with-minimum-effort/)
- [Path with Maximum Probability](https://leetcode.com/problems/path-with-maximum-probability/)
- [Swim in Rising Water](https://leetcode.com/problems/swim-in-rising-water/)
- [GFG – Implementing Dijkstra Algorithm](https://www.geeksforgeeks.org/problems/implementing-dijkstra-set-1-adjacency-matrix/1)
