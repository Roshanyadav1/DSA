---
title: "Largest Square in Matrix (DP on Grid)"
number: 221
slug: 221-largest-square-in-matrix
level: Advanced
difficulty: Medium
patterns: [grid-dp, 2d-dp]
link: https://leetcode.com/problems/maximal-square/
---

## Problem

Given an `m × n` binary matrix of `0`s and `1`s, find the largest **square sub-matrix filled
with 1s** and return its **area** (side²).

- **Input:** binary matrix `mat`
- **Output:** area of the largest all-1 square (0 if there are no 1s)

## Example

```text
Input:
  1 0 1 0 0
  1 0 1 1 1
  1 1 1 1 1
  1 0 0 1 0
Output: 4        (2×2 square at rows 1–2, columns 3–4)

Input:  [[0]]
Output: 0
```

## Approach

Let a cell be the **bottom-right corner** of a square. A square of side `k` ending there exists
only if squares of side `k-1` end at its top, left and top-left neighbours. So the biggest side
is limited by the **smallest** of those three, plus one. One pass over the grid fills it.

**Brute force:** for every cell, try growing a square and check all its cells, O((mn)²) or so.

**DP formulation**
- **State:** `dp[i][j]` = side of the largest all-1 square whose bottom-right corner is `(i, j)`.
- **Transition:** if `mat[i][j] == 1`: `dp[i][j] = 1 + min(dp[i-1][j], dp[i][j-1], dp[i-1][j-1])`; else 0.
- **Base case:** first row / first column: `dp = mat` (a 1 there can only be a 1×1 square).
  Using a padded `(m+1) × (n+1)` table with zeros removes these special cases.
- **Fill order:** row by row, left to right. Answer `(max dp)²`.

**Recursion → memo → tabulation**
1. Memo `f(i, j)` with the transition above (call it for every cell, take the max).
2. Tabulate row by row.
3. Only the previous row is read → O(n) space with one row + a `diag` variable.

## Dry Run

`dp` for the example matrix:

| | c0 | c1 | c2 | c3 | c4 |
|---|---|---|---|---|---|
| r0 | 1 | 0 | 1 | 0 | 0 |
| r1 | 1 | 0 | 1 | 1 | 1 |
| r2 | 1 | 1 | 1 | **2** | **2** |
| r3 | 1 | 0 | 0 | 1 | 0 |

`dp[2][3] = 1 + min(dp[1][3]=1, dp[2][2]=1, dp[1][2]=1) = 2`. Max side 2 → area 4.

## Complexity

- **Time:** O(m · n), one O(1) step per cell.
- **Space:** O(m · n), or O(n) with a rolling row.

## Edge Cases

- All zeros → 0.
- Single row or column → 1 if any 1 exists.
- LeetCode gives `char` cells (`'0'`/`'1'`), so compare with `'1'`.

## Tips & Tricks

- "Largest square of 1s" → `1 + min(top, left, diagonal)`. Remember it as "the weakest neighbour limits you".
- Return **area** vs **side**: read the question; LeetCode wants area.
- Count Square Submatrices (LeetCode 1277) is the same DP with `sum(dp)` instead of `max`.
- Largest **rectangle** of 1s is different: histogram + monotonic stack per row.

## Interview Follow-ups

- Count all square submatrices with all 1s (LeetCode 1277): sum of `dp`.
- Maximal Rectangle (LeetCode 85): histogram per row + stack.
- Largest square with all equal values / of a given character: same DP with an equality check.
