---
title: "Number of islands"
number: 181
slug: 181-number-of-islands
level: Basic
visualizer: number-of-islands
related: dsa/14-graphs/problems/03-number-of-islands
difficulty: Medium
patterns: [grid-dfs, flood-fill, union-find]
link: https://leetcode.com/problems/number-of-islands/
---

> 📖 Full deep-dive with more approaches: [Number of Islands](../../../dsa/14-graphs/problems/03-number-of-islands/)

## Problem

Given an `m x n` grid of `'1'` (land) and `'0'` (water), count the islands. An island is a group of
land cells connected **horizontally or vertically**. Everything outside the grid is water.

- **Input:** `vector<vector<char>> grid`
- **Output:** number of islands

## Example

```text
Input:
  1 1 0 0 0
  1 1 0 0 0
  0 0 1 0 0
  0 0 0 1 1
Output: 3      (B and C touch only diagonally, so they are separate)
```

## Approach

Treat each land cell as a node with edges to its 4 land neighbours. The answer is the number of
**connected components** of land. Each time we find unvisited land, we have found a new island;
we then flood (sink) the whole island so it is never counted again.

1. Scan every cell `(r, c)`.
2. If `grid[r][c] == '1'`: `count++`, then DFS/BFS from it, turning every reachable land cell into `'0'`.
3. Return `count`.

Sinking cells in place doubles as the visited array (copy the grid if mutation is not allowed).

## Dry Run

| Scan cell | Is land? | Action | count |
|---|---|---|---|
| (0,0) | yes | sink (0,0),(0,1),(1,0),(1,1) | 1 |
| (0,1)…(2,1) | no (sunk / water) | - | 1 |
| (2,2) | yes | sink (2,2) | 2 |
| (3,3) | yes | sink (3,3),(3,4) | 3 |

## Complexity

- **Time:** O(m·n), every cell is scanned once and sunk at most once.
- **Space:** O(m·n) worst case, recursion depth when the grid is all land (BFS queue is O(min(m,n))).

## Edge Cases

- All water: 0. All land: 1.
- Single row or single column grid.
- Diagonal neighbours do **not** connect.
- Very large all-land grid: recursion may be deep, prefer BFS.

## Tips & Tricks

- "Count groups / regions / blobs in a grid" means connected components via flood fill.
- Use `dr = {-1,1,0,0}, dc = {0,0,-1,1}` arrays for clean neighbour loops.
- Bounds check **before** reading `grid[nr][nc]`.
- Union-Find shines for the online version (Number of Islands II, land added over time).

## Interview Follow-ups

- Max Area of Island (return the biggest component size).
- Number of Distinct Islands (encode the shape by DFS path).
- Number of Islands II (online additions, Union-Find).
- Count closed islands / surrounded regions (handle border-touching land first).
