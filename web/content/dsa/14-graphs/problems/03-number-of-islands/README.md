---
title: Number of Islands
slug: number-of-islands
difficulty: Medium
order: 3
patterns: [graph, grid, dfs, bfs, flood-fill, union-find]
companies: [Amazon, Meta, Google, Microsoft, Bloomberg, Uber]
leetcode: https://leetcode.com/problems/number-of-islands/
visualizer: number-of-islands
---

## Problem

You are given an `m x n` grid of characters where `'1'` is land and `'0'` is water. An **island**
is a group of land cells connected **horizontally or vertically** (not diagonally), surrounded by
water. The grid's outside is water. Return the **number of islands**.

## Examples

```text
Input:
  1 1 1 1 0
  1 1 0 1 0
  1 1 0 0 0
  0 0 0 0 0
Output: 1
```

```text
Input:
  1 1 0 0 0
  1 1 0 0 0
  0 0 1 0 0
  0 0 0 1 1
Output: 3
Explanation:
  A A . . .
  A A . . .
  . . B . .
  . . . C C       (the B and C cells touch only diagonally -> separate islands)
```

## Constraints

- `1 <= m, n <= 300`
- `grid[i][j]` is `'0'` or `'1'`.

## Intuition

The grid is an **implicit graph**: each land cell is a node, with edges to its land neighbours
up/down/left/right. An island is exactly a **connected component** of that graph, so the question
is "how many connected components of land are there?"

Scan the grid. Every time you find a `'1'` that hasn't been visited, you've discovered a **new
island**: count it, then **flood fill** (DFS/BFS) from it to mark the whole island as visited — so
none of its other cells get counted again.

A neat trick: mark visited cells by **sinking** them (`'1'` → `'0'`) — no separate visited array.

```text
scan (0,0)='1' -> count=1, flood:     1 1 0 0 0         0 0 0 0 0
                                      1 1 0 0 0   -->   0 0 0 0 0
                                      0 0 1 0 0         0 0 1 0 0
                                      0 0 0 1 1         0 0 0 1 1
```

## Approach 1: Brute Force

Union-Find without the grid insight is the "heavier" alternative: create a DSU over all cells, union
each land cell with its right and down land neighbours, then count distinct roots among land cells.

- **Time O(m·n·α)**, **Space O(m·n)** for the DSU arrays. Works well (and extends to
  *Number of Islands II* where land is added dynamically), but uses more memory and code than a
  flood fill.

(A truly naive approach — for every land cell, BFS to check whether it connects to any
earlier-counted cell — is O((m·n)²).)

## Approach 2: Optimal

DFS flood fill:

1. `count = 0`.
2. For each cell `(r, c)`:
   1. If `grid[r][c] == '1'`: `count++`, then `sink(r, c)`.
3. `sink(r, c)`: if out of bounds or not `'1'`, return. Set `grid[r][c] = '0'` and recurse into
   the 4 neighbours.
4. Return `count`.

For very large grids (risk of deep recursion: a 300×300 snake is 90,000 deep) use **BFS** with a
queue instead — the solution includes both.

## Dry Run

Example 2:

| scan cell | value | action | count |
|---|---|---|---|
| (0,0) | 1 | new island → sink (0,0),(0,1),(1,0),(1,1) | 1 |
| (0,1)…(2,1) | 0 (sunk / water) | skip | 1 |
| (2,2) | 1 | new island → sink (2,2) (neighbours are water) | 2 |
| (3,0)…(3,2) | 0 | skip | 2 |
| (3,3) | 1 | new island → sink (3,3),(3,4) | 3 |
| (3,4) | 0 (sunk) | skip | **3** |

## Complexity

- **Time: O(m · n)** — each cell is visited by the scan once and sunk at most once; each sinking
  looks at 4 neighbours.
- **Space: O(m · n)** worst case for the recursion stack / BFS queue (a grid full of land).

## Edge Cases

- All water → 0. All land → 1.
- Single row or single column grids.
- Diagonal-only contact → separate islands (we only use 4 directions).
- If you may not modify the input, use a `visited` matrix (or restore the grid afterwards).

## Follow-ups & Interview Tips

- **Max Area of Island** (LC 695): make the flood fill return the number of cells.
- **Number of Islands II** (LC 305, land added over time): Union-Find, O(k·α) for k additions.
- **Surrounded Regions** / **Pacific Atlantic**: flood fill from the border.
- **Number of Distinct Islands** (LC 694): record the shape as a path signature.
- Always state the graph model: "cells are nodes, 4-directional adjacency are edges, islands are
  connected components."

## Related Problems

- [Max Area of Island](https://leetcode.com/problems/max-area-of-island/)
- [Surrounded Regions](https://leetcode.com/problems/surrounded-regions/)
- [Rotting Oranges](https://leetcode.com/problems/rotting-oranges/)
- [Number of Provinces](https://leetcode.com/problems/number-of-provinces/)
- [GFG – Find the number of islands](https://www.geeksforgeeks.org/problems/find-the-number-of-islands/1)
