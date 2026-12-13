---
title: "Unique Paths (Grid DP)"
number: 222
slug: 222-unique-paths
level: Advanced
visualizer: unique-paths
difficulty: Medium
patterns: [grid-dp, counting-dp, combinatorics]
link: https://leetcode.com/problems/unique-paths/
---

## Problem

A robot starts at the top-left cell of an `m × n` grid and wants to reach the bottom-right cell.
It can only move **right** or **down**. Return the number of distinct paths.

- **Input:** integers `m` (rows), `n` (columns)
- **Output:** number of unique paths

## Example

```text
Input:  m = 3, n = 7
Output: 28

Input:  m = 3, n = 2
Output: 3        (R D D, D R D, D D R)
```

## Approach

The robot enters cell `(i, j)` either from above or from the left, and those two groups of
paths are disjoint. So the count for a cell is the sum of the counts of those two neighbours.
Cells in the first row or first column can be reached in only one way (a straight line).

**Brute force:** recursion `paths(i, j) = paths(i-1, j) + paths(i, j-1)`, O(2^(m+n)).

**DP formulation**
- **State:** `dp[i][j]` = number of paths from `(0, 0)` to `(i, j)`.
- **Transition:** `dp[i][j] = dp[i-1][j] + dp[i][j-1]`.
- **Base case:** `dp[0][j] = 1`, `dp[i][0] = 1`.
- **Fill order:** row by row, left to right. Answer `dp[m-1][n-1]`.

**Recursion → memo → tabulation → 1D → math**
1. Memo `f(i, j)` on an m × n cache.
2. Tabulate row by row.
3. 1D: `row[j] += row[j-1]` (the old `row[j]` is "from above").
4. Math: every path is `m-1` downs and `n-1` rights in some order → `C(m+n-2, m-1)`.

## Dry Run

`m = 3, n = 7`:

| | c0 | c1 | c2 | c3 | c4 | c5 | c6 |
|---|---|---|---|---|---|---|---|
| r0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| r1 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
| r2 | 1 | 3 | 6 | 10 | 15 | 21 | **28** |

## Complexity

- **Time:** O(m · n) DP; O(min(m, n)) with the binomial formula.
- **Space:** O(m · n), O(n) with one row, O(1) with the formula.

## Edge Cases

- `m = 1` or `n = 1` → 1.
- Large grids: the count grows fast; LeetCode keeps it ≤ 2·10⁹, otherwise use `long long` / modulo.
- When computing `C(m+n-2, k)` iteratively, multiply before dividing to stay exact.

## Tips & Tricks

- "Count paths in a grid moving right/down" → `top + left`.
- The first row and column are 1s: forgetting them gives all zeros.
- 1D trick works because you overwrite left-to-right: old value = top, new left value = left.
- Know the combinatorics answer, interviewers like it as a follow-up.

## Interview Follow-ups

- Unique Paths II (LeetCode 63): obstacles → `dp = 0` on blocked cells.
- Minimum Path Sum (#223): `min` instead of `+`, with cell costs.
- Paths that may also move diagonally: add `dp[i-1][j-1]`.
- Count paths with exactly k turns or through a specific cell (multiply two path counts).
