---
title: "Graph representation (adj list, matrix)"
number: 185
slug: 185-graph-representation
level: Basic
difficulty: Easy
patterns: [adjacency-list, adjacency-matrix]
link: https://www.geeksforgeeks.org/problems/print-adjacency-list-1587115620/1
---

## Problem

Given `V` vertices (`0..V-1`) and a list of undirected edges, build both standard representations:

- an **adjacency matrix** `mat[V][V]` with `mat[u][v] = 1` if there is an edge `u-v`;
- an **adjacency list** `adj[V]` where `adj[u]` lists the neighbours of `u`.

Print both. (Weighted graphs store the weight instead of `1`, or `pair<neighbour, weight>` in the list.)

## Example

```text
Input:  V = 4, edges = [[0,1],[0,2],[1,2],[2,3]]

        0 --- 1
         \   /
          \ /
           2 --- 3

Adjacency list:          Adjacency matrix:
  0: 1 2                   0 1 1 0
  1: 0 2                   1 0 1 0
  2: 0 1 3                 1 1 0 1
  3: 2                     0 0 1 0
```

## Approach

Both store "who is connected to whom"; they trade memory against lookup speed.

1. **Matrix:** allocate `V x V` zeros. For each edge `(u, v)` set `mat[u][v] = mat[v][u] = 1`
   (only `mat[u][v]` for a directed graph).
2. **List:** allocate `V` empty vectors. For each edge push `v` into `adj[u]` and `u` into `adj[v]`.
3. Print each.

Which to choose:

| Need | Matrix | List |
|---|---|---|
| Memory | O(V²) | O(V + E) |
| "Is u-v an edge?" | O(1) | O(deg u) |
| Iterate neighbours of u | O(V) | O(deg u) |
| Best for | dense graphs, Floyd-Warshall | sparse graphs, BFS/DFS/Dijkstra |

A third form, the **edge list** `vector<array<int,3>>`, is what Bellman-Ford and Kruskal use.

## Dry Run

| Edge | adj after | matrix cells set |
|---|---|---|
| 0-1 | 0:[1] 1:[0] | (0,1),(1,0) |
| 0-2 | 0:[1,2] 2:[0] | (0,2),(2,0) |
| 1-2 | 1:[0,2] 2:[0,1] | (1,2),(2,1) |
| 2-3 | 2:[0,1,3] 3:[2] | (2,3),(3,2) |

## Complexity

- **Time:** O(V² + E) for the matrix (allocation dominates), O(V + E) for the list.
- **Space:** O(V²) for the matrix, O(V + E) for the list.

## Edge Cases

- Directed graph: add only one direction.
- 1-indexed input: allocate `V + 1` or subtract 1 from each endpoint.
- Self-loop: `adj[u]` gets `u` (twice if you blindly add both directions).
- `V = 1e5`: a matrix would need 1e10 cells, so always use a list.

## Tips & Tricks

- Default to `vector<vector<int>> adj(V)`; it fits almost every interview problem.
- Weighted: `vector<vector<pair<int,int>>> adj` storing `{neighbour, weight}`.
- Use a matrix only when `V <= ~1000` and you need O(1) edge checks or all-pairs DP.
- Common bug: forgetting the reverse edge for undirected graphs.

## Interview Follow-ups

- Convert between the two representations.
- Store a grid as an implicit graph (neighbours computed on the fly, no adj built).
- Compute in-degree and out-degree of every vertex in a directed graph.
