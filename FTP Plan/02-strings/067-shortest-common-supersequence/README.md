---
title: "Shortest Common Supersequence"
number: 67
slug: 067-shortest-common-supersequence
level: Advanced
difficulty: Hard
patterns: [dynamic-programming, lcs]
link: https://leetcode.com/problems/shortest-common-supersequence/
---

## Problem

Given two strings `str1` and `str2`, return the **shortest string that has both as subsequences**. If
several exist, return any of them.

- **Input:** `str1`, `str2` (`1 ≤ length ≤ 1000`, lowercase).
- **Output:** one shortest common supersequence (SCS). Its length is `n + m - LCS(str1, str2)`.

## Example

```text
Input:  str1 = "abac", str2 = "cab"
Output: "cabac"     (length 5 = 4 + 3 - LCS("ab") 2)

Input:  str1 = "geek", str2 = "eke"
Output: "gekek"     (length 5 = 4 + 3 - LCS("ek") 2; "geeke" is equally valid)
```

## Approach

**Intuition:** concatenating both strings works but wastes characters. The characters they **share in
order** (the LCS) only need to be written **once**, so the shortest answer has length `n + m - LCS`.
To build it, walk the LCS table backwards: on a match, write the shared character once; otherwise,
write the character from the string whose step keeps the larger LCS, then append whatever is left.

Brute force: try all interleavings / recursion on both strings, exponential.

1. Build the LCS table `dp` (#66).
2. `i = n`, `j = m`; while both `> 0`:
   - `str1[i-1] == str2[j-1]`: push it once, `i--`, `j--`.
   - else if `dp[i-1][j] >= dp[i][j-1]`: push `str1[i-1]`, `i--`.
   - else: push `str2[j-1]`, `j--`.
3. Push remaining `str1[0..i)` and `str2[0..j)` (backwards), then reverse the result.

## Dry Run

`str1 = "abac"`, `str2 = "cab"`, LCS table (rows str1, cols str2):

| | "" | c | a | b |
|---|---|---|---|---|
| "" | 0 | 0 | 0 | 0 |
| a | 0 | 0 | 1 | 1 |
| b | 0 | 0 | 1 | 2 |
| a | 0 | 0 | 1 | 2 |
| c | 0 | 1 | 1 | 2 |

Backtrack from (4,3):

| (i,j) | chars | move | pushed (reversed build) |
|---|---|---|---|
| (4,3) | c / b | up (2 ≥ 1) | c |
| (3,3) | a / b | up (2 ≥ 1) | ca |
| (2,3) | b / b | match | cab |
| (1,2) | a / a | match | caba |
| (0,1) | leftover str2 | push c | cabac |

Reverse `"cabac"` gives `"cabac"`.

## Complexity

- **Time:** O(n · m) for the table plus O(n + m) for the backtrack.
- **Space:** O(n · m) for the table (needed to reconstruct the string).

## Edge Cases

- No common characters: the answer is just `str1 + str2` (length `n + m`).
- One string is a subsequence of the other: the longer string.
- Identical strings: the string itself.
- Multiple valid answers: any of them is accepted; tie-breaking only changes which one you get.

## Tips & Tricks

- "Shortest string containing both as subsequences" means **LCS, then merge**.
- Memorize `|SCS| = n + m - |LCS|`; often the question only asks for the length.
- Don't forget to flush the leftovers of **both** strings after the loop.
- Build backwards and `reverse` once at the end; prepending to a string is O(n) each time.

## Interview Follow-ups

- Return only the length (no reconstruction, O(min(n, m)) space possible).
- Count the number of distinct shortest supersequences.
- Minimum insertions + deletions to turn `str1` into `str2` (also LCS-based).
- SCS of three strings (3D DP, much more expensive).
