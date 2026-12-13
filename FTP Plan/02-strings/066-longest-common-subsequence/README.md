---
title: "Longest Common Subsequence"
number: 66
slug: 066-longest-common-subsequence
level: Advanced
visualizer: lcs
related: dsa/15-dynamic-programming/problems/04-longest-common-subsequence
difficulty: Medium
patterns: [dynamic-programming, 2d-dp]
link: https://leetcode.com/problems/longest-common-subsequence/
---

> 📖 Full deep-dive with more approaches: [Longest Common Subsequence](../../../dsa/15-dynamic-programming/problems/04-longest-common-subsequence/)

## Problem

Given two strings `text1` and `text2`, return the length of their longest **common subsequence**: a
sequence of characters appearing in both strings in the same relative order, not necessarily
contiguous. Return `0` if there is none.

- **Input:** `text1`, `text2` (`1 ≤ length ≤ 1000`, lowercase).
- **Output:** the LCS length.

## Example

```text
Input:  text1 = "abcde", text2 = "ace"
Output: 3     ("ace")

Input:  text1 = "abc", text2 = "def"
Output: 0
```

## Approach

**Intuition:** look at the last characters of two prefixes. If they're **equal**, they can safely end
the LCS: `1 + LCS(both prefixes shorter)`. If they **differ**, at least one of them is not in the LCS,
so drop one or the other and take the better result. These subproblems overlap heavily, so DP.

Brute force: enumerate all 2ⁿ subsequences of one string and test each against the other, O(2ⁿ · m).

`dp[i][j]` = LCS of `text1[0..i)` and `text2[0..j)`:

1. Row 0 and column 0 are `0` (an empty prefix has an empty LCS).
2. If `text1[i-1] == text2[j-1]`: `dp[i][j] = dp[i-1][j-1] + 1`.
3. Else: `dp[i][j] = max(dp[i-1][j], dp[i][j-1])`.
4. Return `dp[n][m]`. Backtrack from `(n, m)` to rebuild the string itself.

## Dry Run

`text1 = "abcde"` (rows), `text2 = "ace"` (columns); ↖ marks a match

| | "" | a | c | e |
|---|---|---|---|---|
| **""** | 0 | 0 | 0 | 0 |
| **a** | 0 | 1 ↖ | 1 | 1 |
| **b** | 0 | 1 | 1 | 1 |
| **c** | 0 | 1 | 2 ↖ | 2 |
| **d** | 0 | 1 | 2 | 2 |
| **e** | 0 | 1 | 2 | **3 ↖** |

## Complexity

- **Time:** O(n · m), one O(1) cell per pair.
- **Space:** O(n · m); O(min(n, m)) with two rolling rows (but then you can't backtrack the string).

## Edge Cases

- No common characters: `0`.
- Identical strings: their length.
- One string is a subsequence of the other: the shorter length.
- Repeated characters (`"aaaa"` vs `"aa"`): `2`, since each character is used at most once.

## Tips & Tricks

- Two sequences + "common / in order / not necessarily contiguous" means **LCS-style 2D DP**.
- Substring (contiguous) version: on mismatch set `0` instead of `max`, and track the global max.
- Draw the table; most string DPs (edit distance, SCS #67, LPS) are LCS variants with tweaked transitions.
- Off-by-one: use `dp` of size `(n+1) × (m+1)` and compare `text1[i-1]`, `text2[j-1]`.

## Interview Follow-ups

- Print the LCS (backtrack: diagonal on match, else toward the larger neighbor).
- Shortest common supersequence (#67): `n + m - LCS`.
- Longest palindromic subsequence: LCS of `s` and `reverse(s)`.
- Minimum insertions/deletions to convert one string to another: `n - LCS` deletions, `m - LCS` insertions.
