---
title: "Kruskal’s MST algorithm"
number: 190
slug: 190-kruskals-mst-algorithm
level: Intermediate
difficulty: Medium
patterns: [minimum-spanning-tree, union-find, greedy]
link: https://www.geeksforgeeks.org/problems/minimum-spanning-tree/1
---

## Problem

Given a connected, undirected, weighted graph with `V` vertices as an **edge list**, return the
total weight of its Minimum Spanning Tree, using Kruskal's algorithm.

- **Input:** `V`, `edges = [(u, v, w), ...]`
- **Output:** MST weight

## Example

```text
Input:  V = 5, edges (u, v, w):
        0-1 2, 0-3 6, 1-2 3, 1-3 8, 1-4 5, 2-4 7, 3-4 9
Output: 16     (edges 0-1, 1-2, 1-4, 0-3)

Input:  V = 3, edges: 0-1 5, 1-2 3, 0-2 1
Output: 4
```

## Approach

Greedy over edges: take edges from **cheapest to most expensive**, and keep an edge only if it
connects two **different** components (otherwise it would close a cycle). The cheapest edge between
two components is always safe (cut property). Union-Find answers "same component?" in near O(1).

1. Sort edges by weight.
2. Initialise a DSU with `V` singleton sets.
3. For each edge `(u, v, w)`: if `find(u) != find(v)`, `unite` them and `total += w`.
4. Stop once `V-1` edges are taken.

## Dry Run

| Edge (sorted) | find(u) vs find(v) | Taken? | total | edges used |
|---|---|---|---|---|
| 0-1 (2) | different | yes | 2 | 1 |
| 1-2 (3) | different | yes | 5 | 2 |
| 1-4 (5) | different | yes | 10 | 3 |
| 0-3 (6) | different | yes | 16 | 4 = V-1, stop |

## Complexity

- **Time:** O(E log E), dominated by sorting; DSU operations are O(α(V)).
- **Space:** O(V) for the DSU (plus the edge list).

## Edge Cases

- Disconnected graph: fewer than `V-1` edges get taken, so report "no spanning tree".
- Duplicate edges between the same pair: the cheaper one wins naturally.
- Self-loops: `find(u) == find(u)`, always skipped.

## Tips & Tricks

- Given an **edge list**, or "min cost to connect", reach for Kruskal + DSU.
- DSU must have **path compression** (and ideally union by rank/size) to stay fast.
- Sort with a lambda on the weight, or store edges as `{w, u, v}` so default sort works.
- Kruskal processed in reverse (max first) gives a maximum spanning tree.

## Interview Follow-ups

- Connecting Cities With Minimum Cost (LC 1135), Min Cost to Connect All Points (LC 1584).
- Find critical and pseudo-critical edges in the MST (LC 1489).
- Minimum spanning forest when the graph is disconnected.
