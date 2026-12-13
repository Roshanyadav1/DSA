---
title: "M Coloring Problem (Graph + Backtracking)"
number: 129
slug: 129-m-coloring-problem
level: Advanced
difficulty: Medium
patterns: [backtracking, graph, constraint-satisfaction]
link: https://www.geeksforgeeks.org/problems/m-coloring-problem-1587115620/1
---

## Problem

Given an undirected graph with `V` vertices (`0 … V-1`), its edges, and an integer `m`, decide
whether the vertices can be colored with at most `m` colors so that **no two adjacent vertices share
a color**. If possible, show one valid coloring.

- **Input:** `V` (`1 ≤ V ≤ 20`), edge list, `m`.
- **Output:** `true` / `false` (plus a color for each vertex).

## Example

```text
Input:  V = 4, edges = (0,1) (1,2) (2,3) (3,0) (0,2), m = 3
Output: true     colors = [1, 2, 3, 2]

Input:  same graph, m = 2
Output: false    (0, 1, 2 form a triangle, which needs 3 colors)
```

## Approach

**Intuition:** color vertices one by one in index order. For the current vertex, try each color
`1 … m` that none of its already-colored neighbours use. If some vertex later has no legal color,
the problem is an earlier choice, so undo the most recent one and try its next color. Checking only
neighbours keeps each test cheap, and the first conflict prunes the whole subtree.

Brute force: try all `m^V` color assignments and validate each, `O(m^V · E)`.

1. Build adjacency lists; `color[v] = 0` means uncolored.
2. `solve(v)`: if `v == V`, return `true`.
3. For `c = 1 … m`: if no neighbour `u` has `color[u] == c`, set `color[v] = c`;
   if `solve(v + 1)` returns `true`, return `true`; else reset `color[v] = 0`.
4. Return `false`.

## Dry Run

Graph from the example, `m = 3`

| vertex | neighbour colors | tried | assigned |
|--------|------------------|-------|----------|
| 0 | - | 1 | 1 |
| 1 | {1} (from 0) | 1 ✗, 2 | 2 |
| 2 | {1, 2} (from 0, 1) | 1 ✗, 2 ✗, 3 | 3 |
| 3 | {3, 1} (from 2, 0) | 1 ✗, 2 | 2 → all colored, **true** |

With `m = 2`, vertex 2 sees colors {1, 2} and has nothing left; backtracking exhausts every option → `false`.

## Complexity

- **Time:** `O(m^V)` worst case (each vertex tries up to `m` colors), times the degree for each check.
- **Space:** `O(V + E)` for the graph, `O(V)` for colors and recursion.

## Edge Cases

- No edges → `true` for any `m ≥ 1`.
- `m ≥ V` → always `true` (give everyone a different color).
- `m = 1` → `true` only if there are no edges.
- Self-loop → impossible for any `m`.

## Tips & Tricks

- Recognize it: "assign one of k labels so neighbours differ" → graph coloring backtracking.
- `m = 2` is just bipartite checking: BFS/DFS 2-coloring in `O(V + E)`, no backtracking needed.
- Speed-up: color the highest-degree vertices first (most constrained first).
- Common mistake: forgetting to reset `color[v] = 0` before returning `false`, which poisons later checks.

## Interview Follow-ups

- Find the chromatic number (smallest `m`): try `m = 1, 2, …` or use bitmask DP for small `V`.
- Is Graph Bipartite? (LeetCode 785).
- Flower Planting With No Adjacent (LeetCode 1042): degree ≤ 3, 4 colors, greedy works.
- Sudoku (#120) is graph coloring with `m = 9` on a fixed graph.
