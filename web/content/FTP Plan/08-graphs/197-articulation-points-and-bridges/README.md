---
title: "Articulation points & Bridges"
number: 197
slug: 197-articulation-points-and-bridges
level: Advanced
difficulty: Hard
patterns: [dfs, tarjan, low-link]
link: https://leetcode.com/problems/critical-connections-in-a-network/
---

## Problem

Given a connected undirected graph with `V` vertices, find:

- **Articulation points** (cut vertices): vertices whose removal disconnects the graph;
- **Bridges** (critical connections): edges whose removal disconnects the graph.

- **Input:** `V`, edge list
- **Output:** sorted list of articulation points and list of bridges

## Example

```text
Input:  V = 5, edges: 0-1, 1-2, 2-0, 1-3, 3-4

        0 --- 1 --- 3 --- 4
         \   /
           2

Output: articulation points = [1, 3]
        bridges             = [1-3, 3-4]
```

## Approach

Brute force: remove each vertex/edge and check connectivity, O(V·(V+E)) or O(E·(V+E)).

**Tarjan (one DFS):** record `tin[u]` (discovery time) and `low[u]` = the smallest `tin` reachable
from `u`'s subtree using **at most one back edge**. For a tree edge `u -> v`:

- if `low[v] > tin[u]`, the subtree of `v` has no way back to `u` or above without this edge, so
  `u-v` is a **bridge**;
- if `low[v] >= tin[u]` and `u` is not the root, the subtree of `v` cannot get above `u`, so `u` is an
  **articulation point**. The root is one iff it has **2+ DFS children**.

1. `dfs(u, parent)`: set `tin[u] = low[u] = timer++`.
2. For each neighbour `v`: skip the parent edge; if visited, `low[u] = min(low[u], tin[v])` (back edge).
3. Otherwise recurse, then `low[u] = min(low[u], low[v])` and apply the two checks above.

## Dry Run

| Vertex | tin | low (final) | Check on return to parent |
|---|---|---|---|
| 0 | 0 | 0 | root, 1 child → not AP |
| 1 | 1 | 0 | low[1]=0 ≤ tin[0]: 0-1 not a bridge |
| 2 | 2 | 0 (back edge to 0) | low[2]=0 < tin[1]: 1-2 not a bridge |
| 3 | 3 | 3 | low[3]=3 > tin[1]=1: **bridge 1-3**, 1 is **AP** |
| 4 | 4 | 4 | low[4]=4 > tin[3]=3: **bridge 3-4**, 3 is **AP** |

## Complexity

- **Time:** O(V + E), a single DFS.
- **Space:** O(V), `tin`, `low`, and recursion stack.

## Edge Cases

- Root with one child is never an AP; with two or more it always is.
- Leaves are never articulation points.
- Parallel edges: skip the parent by **edge id**, not by vertex, or a doubled edge looks like a bridge.
- Disconnected graph: run DFS from every unvisited vertex.

## Tips & Tricks

- "Critical connection / single point of failure / which edge or router breaks the network" means Tarjan.
- Bridge uses `>`; articulation point uses `>=`. Mixing them up is the #1 bug.
- Use `tin[v]` (not `low[v]`) when updating through a back edge.
- Same `tin/low` machinery powers Tarjan's SCC algorithm.

## Interview Follow-ups

- Critical Connections in a Network (LC 1192): bridges only.
- Biconnected components (group edges by the AP that separates them).
- Minimum Number of Days to Disconnect Island (LC 1568): answer is 0, 1 (AP exists) or 2.
