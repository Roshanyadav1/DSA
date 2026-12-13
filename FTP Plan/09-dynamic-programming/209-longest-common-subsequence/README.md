---
title: "Longest Common Subsequence"
number: 209
slug: 209-longest-common-subsequence
level: Intermediate
visualizer: lcs
related: dsa/15-dynamic-programming/problems/04-longest-common-subsequence
difficulty: Medium
patterns: [2d-dp, string-dp]
link: https://leetcode.com/problems/longest-common-subsequence/
---

> 📖 Full deep-dive with more approaches: [Longest Common Subsequence](../../../dsa/15-dynamic-programming/problems/04-longest-common-subsequence/)

## Problem

Given two strings `a` and `b`, return the length of their **longest common subsequence**:
the longest string that appears in both, in order, but not necessarily contiguously.

- **Input:** strings `a` (length n) and `b` (length m)
- **Output:** LCS length (0 if nothing is shared)

## Example

```text
Input:  a = "abcde", b = "ace"
Output: 3        ("ace")

Input:  a = "abc", b = "def"
Output: 0
```

## Approach

Compare the **last characters** of the two prefixes. If they match, that character can end the
LCS, so take it and shrink both strings. If they don't, at least one of them is not in the LCS,
so drop one character from either string and keep the better result.

**Brute force:** generate all 2ⁿ subsequences of `a` and test each in `b`, O(2ⁿ · m).

**DP formulation**
- **State:** `dp[i][j]` = LCS length of `a[0..i-1]` and `b[0..j-1]`.
- **Transition:** if `a[i-1] == b[j-1]`: `dp[i][j] = dp[i-1][j-1] + 1`;
  else `dp[i][j] = max(dp[i-1][j], dp[i][j-1])`.
- **Base case:** `dp[0][j] = dp[i][0] = 0` (empty prefix).
- **Fill order:** `i = 1 … n`, `j = 1 … m` (row by row).

**Recursion → memo → tabulation**
1. Memo `f(i, j)` on the (n+1) × (m+1) grid.
2. Tabulate row by row; answer `dp[n][m]`.
3. Optional: keep two rows for O(m) space; or walk back from `dp[n][m]` to rebuild the string.

## Dry Run

`a = "abcde"` (rows), `b = "ace"` (columns):

| | "" | a | c | e |
|---|---|---|---|---|
| "" | 0 | 0 | 0 | 0 |
| a | 0 | **1** | 1 | 1 |
| b | 0 | 1 | 1 | 1 |
| c | 0 | 1 | **2** | 2 |
| d | 0 | 1 | 2 | 2 |
| e | 0 | 1 | 2 | **3** |

Bold cells are matches (diagonal + 1). Answer 3.

## Complexity

- **Time:** O(n · m), each cell in O(1).
- **Space:** O(n · m), or O(min(n, m)) with two rolling rows.

## Edge Cases

- One string empty → 0.
- Identical strings → their length.
- No common characters → 0.

## Tips & Tricks

- Two strings + "subsequence" → 2D DP on prefixes `(i, j)`.
- Match → diagonal + 1; mismatch → max(up, left). Memorise this picture.
- Use a `(n+1) × (m+1)` table so the empty-prefix row/column removes all bounds checks.
- Don't confuse with longest common **substring**: there a mismatch resets the cell to 0.

## Interview Follow-ups

- Print the LCS by backtracking from `dp[n][m]` (implemented in `solution.cpp`).
- Longest Palindromic Subsequence (#211) = LCS(s, reverse(s)).
- Min insertions + deletions to turn a into b = `n + m − 2·LCS`.
- Shortest Common Supersequence length = `n + m − LCS`.
