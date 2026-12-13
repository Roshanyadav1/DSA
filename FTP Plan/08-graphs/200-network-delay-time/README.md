---
title: "Network delay time (Dijkstra variant)"
number: 200
slug: 200-network-delay-time
level: Advanced
visualizer: dijkstra
related: dsa/14-graphs/problems/05-network-delay-time
difficulty: Medium
patterns: [dijkstra, shortest-path, heap]
link: https://leetcode.com/problems/network-delay-time/
---

> 📖 Full deep-dive with more approaches: [Network Delay Time](../../../dsa/14-graphs/problems/05-network-delay-time/)

## Problem

A network has `n` nodes labelled `1..n`. `times[i] = (u, v, w)` is a **directed** edge: a signal from
`u` reaches `v` after `w` time units. A signal is sent from node `k`. Return the time until **all**
nodes have received it, or `-1` if some node never does.

- **Input:** `times`, `n`, `k`
- **Output:** minimum time, or `-1`

## Example

```text
Input:  times = [[2,1,1],[2,3,1],[3,4,1]], n = 4, k = 2

     2 --1--> 1
     |
     1
     v
     3 --1--> 4

Output: 2      (1 and 3 at t=1, 4 at t=2)

Input:  times = [[1,2,1]], n = 2, k = 2
Output: -1     (edges are directed; 1 is unreachable from 2)
```

## Approach

The signal travels along every path at once, so each node first receives it at its **shortest-path
distance** from `k`. All nodes have it once the **farthest** one does: answer = `max(dist)`.
Weights are non-negative, so Dijkstra computes `dist`.

1. Build `adj[u] = {(v, w)}` (1-indexed).
2. Dijkstra from `k` with a min-heap of `(dist, node)`, skipping stale entries.
3. If any `dist[i]` is still INF, return `-1`; otherwise return `max(dist[1..n])`.

Bellman-Ford (O(V·E)) also works and is shorter to write, but is slower.

## Dry Run

| Pop (d,u) | Relax | dist[1..4] |
|---|---|---|
| (0,2) | 1→1, 3→1 | [1,0,1,∞] |
| (1,1) | - | [1,0,1,∞] |
| (1,3) | 4→2 | [1,0,1,2] |
| (2,4) | - | max = **2** |

## Complexity

- **Time:** O(E log V), Dijkstra with a binary heap.
- **Space:** O(V + E), adjacency list, dist array and heap.

## Edge Cases

- Unreachable node: `-1`.
- `n = 1`: answer `0`.
- Nodes are **1-indexed**: size arrays `n + 1` and ignore index 0 when taking the max.

## Tips & Tricks

- "Time for all nodes to receive" = max over single-source shortest paths.
- Answer is a **max of mins**: Dijkstra for the mins, one pass for the max.
- Remember the 1-indexing trap and the stale-entry `continue`.
- If all weights were equal, plain BFS would do.

## Interview Follow-ups

- Path With Minimum Effort (LC 1631): Dijkstra where the cost is the max edge on the path.
- Cheapest Flights Within K Stops (LC 787): limited edges, use Bellman-Ford rounds.
- Return which node receives the signal last.
