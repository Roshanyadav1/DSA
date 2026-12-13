---
title: "Hamiltonian path problem"
number: 126
slug: 126-hamiltonian-path-problem
level: Advanced
difficulty: Hard
patterns: [backtracking, graph, bitmask-dp]
link: https://www.geeksforgeeks.org/problems/hamiltonian-path2522/1
---

## Problem

Given an undirected graph with `N` vertices (numbered `1 … N`) and `M` edges, decide whether it
contains a **Hamiltonian path**: a simple path that visits every vertex exactly once (start and end
anywhere). If one exists, print it.

- **Input:** `N` (`1 ≤ N ≤ 10`), the edge list.
- **Output:** `true` / `false` (plus one such path).

## Example

```text
Input:  N = 4, edges = (1,2) (2,3) (3,4) (2,4)
Output: true      path 1 → 2 → 3 → 4

Input:  N = 4, edges = (1,2) (2,3) (2,4)   (a star centred at 2)
Output: false     (1, 3, 4 are all leaves; a path can have only two ends)
```

## Approach

**Intuition:** this is the "visit everything exactly once" search, like the knight's tour but on a
general graph. Pick a start vertex, extend the path to an unvisited neighbour, and backtrack when the
path cannot grow. If the path ever reaches length `N`, every vertex is on it. Since the path can start
anywhere, try every vertex as the start.

Brute force: try all `N!` vertex orders and check each consecutive pair, `O(N! · N)`. Backtracking is
the same search but abandons an order as soon as two consecutive vertices are not adjacent.

1. Build an adjacency matrix (`O(1)` edge check).
2. For each start `s`: mark it visited, `path = [s]`, call `dfs(s, 1)`.
3. `dfs(u, count)`: if `count == N`, return `true`.
4. For each unvisited neighbour `v`: mark it, push it, and if `dfs(v, count + 1)` succeeds return `true`; else unmark and pop.

**Bitmask DP** (for `N` up to ~20): `dp[mask][v]` = "some path covers exactly `mask` and ends at `v`".
`O(2^N · N²)` time, guaranteed rather than exponential-in-`N!`.

## Dry Run

Graph 1: `1-2, 2-3, 3-4, 2-4`, start at 1

| path | current | unvisited neighbours | action |
|------|---------|----------------------|--------|
| [1] | 1 | 2 | go 2 |
| [1,2] | 2 | 3, 4 | go 3 |
| [1,2,3] | 3 | 4 | go 4 |
| [1,2,3,4] | 4 | - | count = 4 = N → **true** |

## Complexity

- **Time:** `O(N!)` worst case for backtracking (each level has fewer choices); `O(2^N · N²)` for the bitmask DP.
- **Space:** `O(N²)` adjacency matrix, `O(N)` path and recursion (`O(2^N · N)` for the DP).

## Edge Cases

- `N = 1` → trivially `true`.
- Disconnected graph → always `false` (quick pre-check with one DFS).
- More than two vertices of degree 1 → `false` immediately.
- Self-loops and duplicate edges should be ignored.

## Tips & Tricks

- Recognize it: "visit all vertices exactly once" → Hamiltonian path → NP-complete, so expect small `N`.
- Do not confuse with **Euler** path ("use every *edge* once"), which is easy (degree parity check).
- If `N ≤ 20`, prefer bitmask DP; if `N ≤ 10`, plain backtracking is simplest.
- Common mistake: only trying vertex 1 as the start.

## Interview Follow-ups

- Hamiltonian **cycle** (path must return to the start).
- Travelling Salesman: shortest Hamiltonian cycle with bitmask DP, `O(2^N · N²)`.
- Shortest Path Visiting All Nodes (LeetCode 847): BFS over `(node, mask)` states.
- Count all Hamiltonian paths.
