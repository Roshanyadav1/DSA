---
title: "Longest Palindromic Subsequence"
number: 211
slug: 211-longest-palindromic-subsequence
level: Intermediate
difficulty: Medium
patterns: [interval-dp, string-dp, lcs]
link: https://leetcode.com/problems/longest-palindromic-subsequence/
---

## Problem

Given a string `s`, return the length of its longest **subsequence** that reads the same
forwards and backwards.

- **Input:** string `s` (1 ≤ n ≤ 1000)
- **Output:** length of the longest palindromic subsequence

## Example

```text
Input:  s = "bbbab"
Output: 4        ("bbbb")

Input:  s = "cbbd"
Output: 2        ("bb")
```

## Approach

Look at the two ends of a substring `s[i..j]`. If `s[i] == s[j]`, both can wrap a palindrome
taken from the inside `s[i+1..j-1]`, adding 2. If they differ, they can't both be used, so drop
one end and keep the better result. This is **interval DP**: each answer depends on shorter
intervals.

(Equivalent trick: LPS(s) = LCS(s, reverse(s)), see #209.)

**Brute force:** check all 2ⁿ subsequences for being palindromes, O(2ⁿ · n).

**DP formulation**
- **State:** `dp[i][j]` = LPS length inside `s[i..j]`.
- **Transition:** `s[i] == s[j]` → `dp[i][j] = dp[i+1][j-1] + 2`;
  else `dp[i][j] = max(dp[i+1][j], dp[i][j-1])`.
- **Base case:** `dp[i][i] = 1`; `dp[i][j] = 0` when `i > j` (empty).
- **Fill order:** `i` from `n-1` **down** to 0, `j` from `i+1` **up** to `n-1`
  (so `dp[i+1][*]` and `dp[i][j-1]` are ready).

**Recursion → memo → tabulation**
1. Memo `f(i, j)` with the transition above on an n × n cache.
2. Tabulate with the fill order above; answer `dp[0][n-1]`.

## Dry Run

`s = "bbbab"`, table `dp[i][j]` (only `i ≤ j` used):

| i \ j | 0 b | 1 b | 2 b | 3 a | 4 b |
|-------|-----|-----|-----|-----|-----|
| 0 b | 1 | 2 | 3 | 3 | **4** |
| 1 b | | 1 | 2 | 2 | 3 |
| 2 b | | | 1 | 1 | 3 |
| 3 a | | | | 1 | 1 |
| 4 b | | | | | 1 |

`dp[0][4]`: `s[0] == s[4] = 'b'` → `dp[1][3] + 2 = 2 + 2 = 4`.

## Complexity

- **Time:** O(n²), one O(1) cell per pair `i ≤ j`.
- **Space:** O(n²), reducible to O(n) with two rows.

## Edge Cases

- Single character → 1.
- All characters distinct → 1.
- Already a palindrome → n.
- `j = i + 1` with equal chars → `dp[i+1][i]` is the empty interval = 0, giving 2.

## Tips & Tricks

- "Palindromic subsequence" → interval DP on `(i, j)`, or LCS with the reverse.
- Fill by increasing length (or `i` descending): the most common bug is the wrong fill order.
- Subsequence ≠ substring: Longest Palindromic **Substring** uses expand-around-center.
- Min insertions (or deletions) to make `s` a palindrome = `n − LPS`.

## Interview Follow-ups

- Minimum insertions to make a palindrome (LeetCode 1312) = `n − LPS`.
- Count palindromic subsequences (LeetCode 730).
- Longest palindromic substring (LeetCode 5).
- Palindrome partitioning (#215).
