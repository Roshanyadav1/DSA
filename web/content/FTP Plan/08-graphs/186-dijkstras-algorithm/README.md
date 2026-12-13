---
title: "Dijkstra’s algorithm"
number: 186
slug: 186-dijkstras-algorithm
level: Intermediate
visualizer: dijkstra
related: dsa/14-graphs/problems/05-network-delay-time
difficulty: Medium
patterns: [dijkstra, shortest-path, heap]
link: https://www.geeksforgeeks.org/problems/implementing-dijkstra-set-1-adjacency-matrix/1
---

> 📖 Full deep-dive with more approaches: [Network Delay Time](../../../dsa/14-graphs/problems/05-network-delay-time/)

## Problem

Given a weighted graph with `V` vertices and **non-negative** edge weights, and a source `src`,
return `dist[v]`, the length of the shortest path from `src` to every vertex (`-1` or INF if unreachable).

- **Input:** `V`, `adj[u] = {(v, w), ...}`, `src`
- **Output:** vector `dist`

## Example

```text
Input:  V = 5, undirected edges (u, v, w):
        0-1 4, 0-2 1, 2-1 2, 1-3 1, 2-3 5, 3-4 3      src = 0

Output: dist = [0, 3, 1, 4, 7]
```

## Approach

With non-negative weights, the unvisited vertex with the **smallest tentative distance** is already
final: any other route to it would go through a vertex that is at least as far, and adding
non-negative edges can only make it longer. So always expand the closest vertex next, using a min-heap.

1. `dist[] = INF`, `dist[src] = 0`, push `(0, src)` into a min-heap.
2. Pop `(d, u)`. If `d > dist[u]` it is a stale entry, skip it.
3. For each `(v, w)`: if `dist[u] + w < dist[v]`, update `dist[v]` and push `(dist[v], v)`.
4. When the heap is empty, `dist` holds the answers.

## Dry Run

| Pop (d,u) | Relaxations | dist after |
|---|---|---|
| (0,0) | 1→4, 2→1 | [0,4,1,∞,∞] |
| (1,2) | 1→3, 3→6 | [0,3,1,6,∞] |
| (3,1) | 3→4 | [0,3,1,4,∞] |
| (4,1) stale | skip | |
| (4,3) | 4→7 | [0,3,1,4,7] |
| (6,3) stale | skip | |
| (7,4) | - | final |

## Complexity

- **Time:** O((V + E) log V), each edge can push one heap entry, each heap op costs log.
- **Space:** O(V + E), the adjacency list and up to E heap entries.

## Edge Cases

- Unreachable vertices keep INF; convert to `-1` if asked.
- **Negative weights:** Dijkstra is wrong, use Bellman-Ford.
- Zero-weight edges are fine.
- Use `long long` when weights × path length can exceed `int`.

## Tips & Tricks

- "Shortest path / minimum cost / minimum time" with non-negative weights means Dijkstra.
- `priority_queue<pair<int,int>, vector<...>, greater<...>>` stores `(dist, node)`, distance first.
- The stale check `if (d > dist[u]) continue;` is what keeps it O(E log V).
- Unweighted graph? Plain BFS is enough. Weights 0/1? 0-1 BFS with a deque.

## Interview Follow-ups

- Network Delay Time (max of `dist`), Path With Minimum Effort, Cheapest Flights Within K Stops.
- Reconstruct the actual path (store `parent[v]` on every relaxation).
- Count the number of shortest paths (LC 1976).
