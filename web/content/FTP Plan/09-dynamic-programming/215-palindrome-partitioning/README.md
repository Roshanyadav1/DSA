---
title: "Palindrome Partitioning"
number: 215
slug: 215-palindrome-partitioning
level: Intermediate
difficulty: Hard
patterns: [partition-dp, palindrome-table, 1d-dp]
link: https://leetcode.com/problems/palindrome-partitioning-ii/
---

## Problem

Given a string `s`, cut it into pieces so that **every piece is a palindrome**. Return the
**minimum number of cuts** needed.

- **Input:** string `s` (1 ≤ n ≤ 2000)
- **Output:** minimum cuts

## Example

```text
Input:  s = "aab"
Output: 1        ("aa" | "b")

Input:  s = "ababbbabbababa"
Output: 3        ("a" | "babbbab" | "b" | "ababa")
```

## Approach

Decide the **last piece**: if `s[j..i]` is a palindrome, the cost for prefix `s[0..i]` is one
cut more than the best for `s[0..j-1]`. Checking "is `s[j..i]` a palindrome?" again and again
is slow, so precompute a palindrome table with its own small DP.

**Brute force:** backtracking over every cut position, O(2ⁿ · n).
(The interval-DP version like MCM, `dp[i][j] = min_k`, is O(n³): correct but too slow for n = 2000.)

**DP formulation**
- **Helper state:** `pal[j][i]` = true if `s[j..i]` is a palindrome:
  `pal[j][i] = s[j] == s[i] && (i - j < 2 || pal[j+1][i-1])`.
- **State:** `cuts[i]` = min cuts for the prefix `s[0..i]`.
- **Transition:** if `pal[0][i]` → `cuts[i] = 0`; else `cuts[i] = min over j ≥ 1 with pal[j][i] of cuts[j-1] + 1`.
- **Base case:** `cuts[0] = 0` (one char is a palindrome).
- **Fill order:** `i = 0 … n-1`; fill `pal` for all `j ≤ i` before using it (`j` descending works).

**Recursion → memo → tabulation**
1. Recursion `f(i)` = min pieces for suffix `s[i..]` = `min over j with pal(i..j) of 1 + f(j+1)`; `f(n) = 0`; answer `f(0) - 1`.
2. Memoize `f(i)` (O(n) states, O(n) work each).
3. Tabulate the prefix version `cuts[i]` alongside the `pal` table.

## Dry Run

`s = "aab"`:

| i | prefix | palindromic last pieces `s[j..i]` | cuts[i] |
|---|--------|-----------------------------------|---------|
| 0 | a | "a" (j=0) | 0 |
| 1 | aa | "aa" (j=0) → whole prefix | 0 |
| 2 | aab | "b" (j=2): cuts[1] + 1 = 1 | **1** |

## Complexity

- **Time:** O(n²): the palindrome table is O(n²) and each `cuts[i]` scans O(n) starts.
- **Space:** O(n²) for `pal` (expand-around-center can reduce it to O(n)).

## Edge Cases

- Whole string already a palindrome → 0.
- All characters distinct → `n - 1`.
- Single character → 0.

## Tips & Tricks

- "Minimum cuts / pieces such that each piece satisfies P" → front/last-partition 1D DP.
- Precompute `pal` first; checking palindromes inside the loop makes it O(n³).
- Answer = pieces − 1 if you count pieces in the recursion; don't forget the −1.
- Palindrome Partitioning I (LeetCode 131) asks for *all* partitions: that's backtracking.

## Interview Follow-ups

- List all palindrome partitions (LeetCode 131), backtracking + the `pal` table.
- Partition into exactly k palindromes with minimum changes (LeetCode 1278).
- Word Break (#225) uses the same "last piece" structure with a dictionary check.
