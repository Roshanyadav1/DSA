---
title: "DFS traversal"
number: 177
slug: 177-dfs-traversal
level: Basic
visualizer: dfs-graph
related: dsa/14-graphs/problems/02-dfs-traversal
difficulty: Easy
patterns: [dfs, recursion]
link: https://www.geeksforgeeks.org/problems/depth-first-traversal-for-a-graph/1
---

> 📖 Full deep-dive with more approaches: [DFS Traversal of a Graph](../../../dsa/14-graphs/problems/02-dfs-traversal/)

## Problem

Given an undirected graph with `V` vertices (`0..V-1`) as an adjacency list `adj`, return the
Depth-First Search order starting from vertex `0`, visiting neighbours in the order they appear in
`adj[u]`.

- **Input:** `V`, `adj`
- **Output:** vector of vertices in DFS order

## Example

```text
Input:  adj = [[2,3,1], [0], [0,4], [0], [2]]

            0
          / | \
         2  3  1
         |
         4

Output: [0, 2, 4, 3, 1]
```

## Approach

DFS goes **as deep as possible** along one branch before backtracking. Recursion (or an explicit
stack) remembers where to come back to.

1. Keep a `visited` array.
2. `dfs(u)`: mark `u` visited, append it to the answer.
3. For each neighbour `v` of `u` in order, if not visited, call `dfs(v)`.
4. Call `dfs(0)` and return the answer.

For very deep graphs (1e5+ nodes in a line) use an explicit stack to avoid stack overflow; push
neighbours in **reverse** to keep the same order as the recursive version.

## Dry Run

| Call | Visited after | Answer |
|---|---|---|
| dfs(0) | {0} | [0] |
| dfs(2) | {0,2} | [0,2] |
| dfs(4) | {0,2,4} | [0,2,4] |
| back to 0, dfs(3) | {0,2,4,3} | [0,2,4,3] |
| dfs(1) | {0,1,2,3,4} | [0,2,4,3,1] |

## Complexity

- **Time:** O(V + E), each vertex is entered once and each adjacency list is scanned once.
- **Space:** O(V), visited array plus recursion depth up to V.

## Edge Cases

- Single vertex: `[0]`.
- Disconnected graph: run `dfs` from every unvisited vertex.
- A path graph of length 1e5: recursion may overflow, switch to an iterative stack.

## Tips & Tricks

- "Explore all paths", "connected components", "cycle detection", "topological order" usually start from DFS.
- Mark visited **on entry** to the function, before looping neighbours.
- Pre-order (on entry) vs post-order (on exit) is the key idea behind topo sort and SCCs.
- Iterative DFS: push neighbours in reverse order to match recursive output.

## Interview Follow-ups

- Count connected components with DFS.
- Detect a cycle in undirected (parent check) and directed (recursion stack) graphs.
- Record entry/exit times (used in Tarjan's bridges and SCC algorithms).
