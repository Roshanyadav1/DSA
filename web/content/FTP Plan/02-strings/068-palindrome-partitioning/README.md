---
title: "Palindrome Partitioning"
number: 68
slug: 068-palindrome-partitioning
level: Advanced
difficulty: Medium
patterns: [backtracking, dynamic-programming]
link: https://leetcode.com/problems/palindrome-partitioning/
---

## Problem

Given a string `s`, split it into pieces so that **every piece is a palindrome**, and return **all**
such partitions.

- **Input:** a string `s` (`1 ≤ |s| ≤ 16`, lowercase).
- **Output:** a list of partitions, each a list of palindromic substrings (any order).

## Example

```text
Input:  s = "aab"
Output: [["a","a","b"], ["aa","b"]]

Input:  s = "a"
Output: [["a"]]
```

## Approach

**Intuition:** every partition is a sequence of choices "where does the next piece end?". From
position `start`, try every end `e`; if `s[start..e]` is a palindrome, take it and recurse on the rest.
When `start == n`, the current list is a complete partition. To avoid re-checking the same substrings,
precompute `isPal[i][j]` with DP: `s[i] == s[j]` and (`j - i < 2` or `isPal[i+1][j-1]`).

There's no polynomial shortcut since the **output** itself can be exponential (`"aaaa..."` has 2ⁿ⁻¹ partitions).

1. Fill `isPal[i][j]` for `i` from `n-1` down to `0`, `j` from `i` to `n-1`.
2. `backtrack(start)`: if `start == n`, save `path`.
3. For `e = start..n-1`: if `isPal[start][e]`, push `s.substr(start, e-start+1)`, `backtrack(e+1)`, pop.

## Dry Run

`s = "aab"`

| call (start) | try piece | palindrome? | path after push | result |
|---|---|---|---|---|
| 0 | "a" | yes | [a] | recurse |
| 1 | "a" | yes | [a,a] | recurse |
| 2 | "b" | yes | [a,a,b] | start=3, **save** |
| 1 | "ab" | no | [a] | skip |
| 0 | "aa" | yes | [aa] | recurse |
| 2 | "b" | yes | [aa,b] | **save** |
| 0 | "aab" | no | [] | skip |

## Complexity

- **Time:** O(n · 2ⁿ) worst case: up to 2ⁿ⁻¹ partitions, each costing O(n) to copy. The `isPal` table is O(n²).
- **Space:** O(n²) for `isPal` plus O(n) recursion depth (output not counted).

## Edge Cases

- Single character: one partition.
- All same characters (`"aaa"`): every split is valid, 2ⁿ⁻¹ partitions.
- No palindromes longer than 1 (`"abc"`): exactly one partition of single characters.

## Tips & Tricks

- "Return **all** ways to split / partition" means **backtracking** (choose, recurse, un-choose).
- Precomputing `isPal` turns each check into O(1); fill rows from the bottom so `isPal[i+1][j-1]` is ready.
- Pass `path` by reference and pop after recursion; don't copy vectors on every call.
- If the question asks for the **minimum number of cuts**, it's a different (DP-only) problem.

## Interview Follow-ups

- **Palindrome Partitioning II** (LeetCode 132): minimum cuts, `cuts[i] = min(cuts[j-1] + 1)` over palindromic `s[j..i]`, O(n²).
- Count the number of palindromic partitions (DP instead of enumeration).
- Partition into exactly `k` palindromes, or with minimum changes (LeetCode 1278).
- Word break (#62) uses the same "split into valid pieces" recursion with a dictionary.
