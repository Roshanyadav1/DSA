---
title: "Kruskal’s Algorithm with DSU"
number: 242
slug: 242-kruskals-algorithm-with-dsu
level: System Design & DSU
visualizer: union-find
difficulty: Medium
patterns: [union-find, greedy, minimum-spanning-tree]
link: https://www.geeksforgeeks.org/problems/minimum-spanning-tree/1
---

## Problem

You are given a connected, undirected, weighted graph with `V` vertices (`0..V-1`) and an edge list `(u, v, w)`. Find a **Minimum Spanning Tree (MST)**: a subset of `V − 1` edges that connects all vertices with **no cycle** and the **minimum total weight**. Return the total weight (and the chosen edges).

## Example

```text
Input:  V = 4
        edges = (0,1,10) (0,2,6) (0,3,5) (1,3,15) (2,3,4)
Output: 19
MST edges: (2,3,4) (0,3,5) (0,1,10)
```

## Approach

**Intuition:** Kruskal's is greedy: **always take the cheapest remaining edge that does not form a cycle**. The *cut property* guarantees this is safe. For any split of the vertices into two groups, the lightest edge crossing the split belongs to some MST. The only question is "would this edge form a cycle?", which is the same as asking whether `u` and `v` are already connected. DSU answers that in near O(1), and `unite` returns `false` exactly when the edge would close a cycle.

Brute force: enumerate all spanning trees and keep the cheapest, which is exponential. (Prim's with a heap is the other O(E log V) MST algorithm.)

1. Sort the edges by weight, ascending.
2. Create a DSU over `V` vertices.
3. For each edge `(u, v, w)`: if `unite(u, v)` succeeds, add `w` to the total and record the edge.
4. Stop once `V − 1` edges are taken. If fewer are taken at the end, the graph is disconnected and has no MST (only a forest).

## Dry Run

Sorted edges: (2,3,4) (0,3,5) (0,2,6) (0,1,10) (1,3,15)

| Edge | find(u), find(v) | Action | Total | Edges taken |
|------|------------------|--------|-------|-------------|
| (2,3,4) | 2, 3 | unite | 4 | 1 |
| (0,3,5) | 0, 2 | unite | 9 | 2 |
| (0,2,6) | same root | skip (cycle) | 9 | 2 |
| (0,1,10) | 0's root, 1 | unite | 19 | 3 = V−1 → stop |

## Complexity

- **Time:** O(E log E), dominated by sorting. The DSU work is O(E · α(V)).
- **Space:** O(V + E), for the DSU arrays plus the edge list or its sorted copy.

## Edge Cases

- Disconnected graph: fewer than `V − 1` edges are taken. Report "no MST" or return the minimum spanning forest.
- Parallel edges between the same pair: the cheaper one is taken and the others are skipped as cycles.
- Self-loops `(u, u, w)`: `unite` returns `false`, so they are skipped automatically.
- Equal weights: the MST weight is unique, but the edge set may not be.
- `V = 1`: total 0, no edges.

## Tips & Tricks

- The cue for MST is "connect all nodes with minimum total cost" (cities, points, cables).
- Kruskal = **sort edges + DSU**. Prim = **heap + visited set**. Kruskal is the natural choice for an edge list or a sparse graph.
- Remember the one-liner: `if (dsu.unite(u, v)) total += w;`
- Exit early after `V − 1` edges.
- Common mistake: forgetting to check connectivity at the end. A disconnected graph has no spanning tree.

## Interview Follow-ups

- Min Cost to Connect All Points (LeetCode 1584): build all O(n²) edges from Manhattan distances.
- Find critical and pseudo-critical edges in an MST (LeetCode 1489).
- Maximum spanning tree: sort descending.
- Optimize Water Distribution (LeetCode 1168): add a virtual node for the "build a well" cost.
