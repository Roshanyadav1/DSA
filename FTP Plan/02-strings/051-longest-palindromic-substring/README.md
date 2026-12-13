---
title: "Longest Palindromic Substring"
number: 51
slug: 051-longest-palindromic-substring
level: Intermediate
difficulty: Medium
patterns: [expand-around-center, dynamic-programming]
link: https://leetcode.com/problems/longest-palindromic-substring/
---

## Problem

Given a string `s`, return its longest **contiguous** substring that is a palindrome. If several have
the same maximum length, return any one (the code returns the leftmost).

- **Input:** a string `s` (`1 ≤ |s| ≤ 1000`, letters and digits).
- **Output:** the longest palindromic substring.

## Example

```text
Input:  s = "babad"
Output: "bab"     ("aba" is also valid)

Input:  s = "cbbd"
Output: "bb"
```

## Approach

**Intuition:** every palindrome mirrors around a **center**. There are only `2n - 1` centers: each
character (odd length) and each gap between two characters (even length). From each center, expand
outward while both ends match. The widest expansion is the answer, with no extra memory needed.

Brute force: check all O(n²) substrings, each in O(n), for O(n³). DP (`dp[i][j] = s[i]==s[j] && dp[i+1][j-1]`)
is O(n²) time but also O(n²) space.

Optimal (expand around center):

1. `best_start = 0`, `best_len = 1`.
2. For each `i`, expand from `(i, i)` (odd) and from `(i, i+1)` (even):
   - while `l >= 0`, `r < n`, `s[l] == s[r]`: `l--`, `r++`.
   - the palindrome is `s[l+1 .. r-1]`, length `r - l - 1`; update the best.
3. Return `s.substr(best_start, best_len)`.

## Dry Run

`s = "babad"`

| center | type | expands to | length | best |
|---|---|---|---|---|
| 0 (b) | odd | "b" | 1 | "b" |
| 0-1 | even | none (b≠a) | 0 | "b" |
| 1 (a) | odd | "bab" | 3 | **"bab"** |
| 1-2 | even | none | 0 | "bab" |
| 2 (b) | odd | "aba" | 3 | "bab" (not longer) |
| 3 (a) | odd | "a" (b≠d) | 1 | "bab" |
| 4 (d) | odd | "d" | 1 | "bab" |

## Complexity

- **Time:** O(n²), with `2n - 1` centers each expanding up to O(n).
- **Space:** O(1), only indices.

## Edge Cases

- Single character: the string itself.
- All same characters (`"aaaa"`): the whole string (found from the even center in the middle).
- No repeats (`"abc"`): any single character.
- Even-length answer (`"cbbd"`): you need the even centers, the classic thing people forget.

## Tips & Tricks

- "Longest palindromic **substring**" means **expand around center**; "**subsequence**" means LCS-style DP.
- Always do both odd and even expansions from each index.
- After the while loop the window is one step too wide on each side: length is `r - l - 1`, start `l + 1`.
- Manacher's algorithm gives O(n); know its name and the idea (reuse mirror radii), even if you don't code it.

## Interview Follow-ups

- Count all palindromic substrings (LeetCode 647): same expansion, count instead of max.
- Longest palindromic subsequence (LeetCode 516): LCS of `s` and `reverse(s)`.
- Do it in O(n) with Manacher's algorithm.
- Shortest palindrome by adding characters in front (KMP on `s + '#' + reverse(s)`).
