---
title: "Prim’s MST algorithm"
number: 189
slug: 189-prims-mst-algorithm
level: Intermediate
difficulty: Medium
patterns: [minimum-spanning-tree, greedy, heap]
link: https://www.geeksforgeeks.org/problems/minimum-spanning-tree/1
---

## Problem

Given a connected, undirected, weighted graph with `V` vertices, return the total weight of a
**Minimum Spanning Tree** (MST): a subset of `V-1` edges that connects all vertices with the
smallest possible total weight.

- **Input:** `V`, `adj[u] = {(v, w), ...}`
- **Output:** MST weight

## Example

```text
Input:  V = 5, edges (u, v, w):
        0-1 2, 0-3 6, 1-2 3, 1-3 8, 1-4 5, 2-4 7, 3-4 9

        0 --2-- 1 --3-- 2
        |     / |       |
        6   8   5       7
        | /     |       |
        3 --9-- 4 ------+

Output: 16     (edges 0-1, 1-2, 1-4, 0-3)
```

## Approach

**Cut property:** for any split of the vertices into "in the tree" and "not yet", the cheapest edge
crossing the split is safe to add to an MST. Prim grows one tree from a start vertex and keeps taking
the cheapest edge leaving it, using a min-heap.

1. `inMST[] = false`; push `(0, vertex 0)` into a min-heap of `(weight, vertex)`.
2. Pop `(w, u)`. If `u` is already in the MST, skip (stale entry).
3. Otherwise add it: `inMST[u] = true`, `total += w`.
4. Push `(wt, v)` for every neighbour `v` not in the MST.
5. Stop when the heap is empty (or `V` vertices are in the tree).

## Dry Run

| Pop (w,u) | In MST? | total | Pushed |
|---|---|---|---|
| (0,0) | no, add | 0 | (2,1), (6,3) |
| (2,1) | no, add | 2 | (3,2), (8,3), (5,4) |
| (3,2) | no, add | 5 | (7,4) |
| (5,4) | no, add | 10 | (9,3) |
| (6,3) | no, add | 16 | - |
| (7,4), (8,3), (9,3) | yes, skip | 16 | - |

## Complexity

- **Time:** O(E log E) ≈ O(E log V), each edge is pushed at most twice.
- **Space:** O(V + E), adjacency list, visited array and heap.

## Edge Cases

- Disconnected graph: no spanning tree exists; Prim only covers the start's component (check the count).
- Equal weights: MST weight is unique even if the tree is not.
- `V = 1`: weight 0.

## Tips & Tricks

- "Connect all points / cities with minimum cost" is MST.
- Prim looks like Dijkstra, but the key is the **edge weight**, not `dist[u] + w`.
- Prim (heap) suits dense graphs / adjacency lists; Kruskal suits edge lists.
- Skip a popped vertex that is already in the MST, otherwise you double count.

## Interview Follow-ups

- Min Cost to Connect All Points (LC 1584): dense graph, O(V²) Prim without a heap.
- Return the MST edges, not just the weight (store the parent with each heap entry).
- Second-best MST, or check if an edge belongs to some MST (LC 1489).
