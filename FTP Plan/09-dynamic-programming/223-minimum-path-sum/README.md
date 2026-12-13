---
title: "Minimum Path Sum (Grid DP)"
number: 223
slug: 223-minimum-path-sum
level: Advanced
difficulty: Medium
patterns: [grid-dp, 2d-dp]
link: https://leetcode.com/problems/minimum-path-sum/
---

## Problem

Given an `m × n` grid of non-negative integers, find a path from the top-left to the
bottom-right cell, moving only **right** or **down**, that **minimises the sum** of the numbers
along the path (both end cells included).

- **Input:** `grid[m][n]`
- **Output:** minimum path sum

## Example

```text
Input:  grid = [[1, 3, 1],
                [1, 5, 1],
                [4, 2, 1]]
Output: 7        (1 → 3 → 1 → 1 → 1)

Input:  grid = [[1, 2, 3],
                [4, 5, 6]]
Output: 12       (1 → 2 → 3 → 6)
```

## Approach

Same shape as Unique Paths (#222), but instead of **counting** the ways into a cell we keep the
**cheapest** one. The best path into `(i, j)` arrives from the top or the left, whichever is
cheaper, then pays `grid[i][j]`. Greedy (always step to the smaller neighbour) fails because a
cheap step now can lead into an expensive region later.

**Brute force:** try all `C(m+n-2, m-1)` paths recursively, exponential.

**DP formulation**
- **State:** `dp[i][j]` = min sum of a path from `(0, 0)` to `(i, j)`.
- **Transition:** `dp[i][j] = grid[i][j] + min(dp[i-1][j], dp[i][j-1])`.
- **Base case:** `dp[0][0] = grid[0][0]`; first row only from the left, first column only from above
  (prefix sums).
- **Fill order:** row by row, left to right. Answer `dp[m-1][n-1]`.

**Recursion → memo → tabulation → 1D**
1. Memo `f(i, j)` returning INF for out-of-grid cells.
2. Tabulate row by row.
3. Rolling row: `row[j] = grid[i][j] + min(row[j] /*top*/, row[j-1] /*left*/)`.

## Dry Run

`grid = [[1,3,1],[1,5,1],[4,2,1]]`, the `dp` table:

| | c0 | c1 | c2 |
|---|---|---|---|
| r0 | 1 | 4 | 5 |
| r1 | 2 | 7 | 6 |
| r2 | 6 | 8 | **7** |

`dp[2][2] = 1 + min(dp[1][2] = 6, dp[2][1] = 8) = 7`.

## Complexity

- **Time:** O(m · n).
- **Space:** O(m · n), or O(n) with a rolling row (or O(1) by writing into `grid`).

## Edge Cases

- Single cell → that value.
- Single row / column → sum of all values.
- Using `INT_MAX` for out-of-bounds then adding to it overflows; handle edges explicitly or use a large-but-safe INF.

## Tips & Tricks

- "Min/max cost path, moves right/down" → `cell + min(top, left)`.
- Explain why greedy fails with a tiny counterexample; it shows you understand why DP is needed.
- Fill the first row and column first (prefix sums) to avoid bounds checks.
- If moves go in all 4 directions, DP breaks (cycles) → use Dijkstra.

## Interview Follow-ups

- Print the path: backtrack choosing the smaller of top/left.
- Triangle (LeetCode 120) and Minimum Falling Path Sum (LeetCode 931): same idea, different neighbours.
- Cherry Pickup: two walkers at once → 3D DP.
- Four-direction moves with non-negative costs → Dijkstra (LeetCode 1631 variant).
