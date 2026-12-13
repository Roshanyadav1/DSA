---
title: "Palindrome partitioning (backtracking)"
number: 128
slug: 128-palindrome-partitioning
level: Advanced
difficulty: Medium
patterns: [backtracking, dynamic-programming, string]
link: https://leetcode.com/problems/palindrome-partitioning/
---

## Problem

Given a string `s`, split it into pieces so that **every piece is a palindrome**. Return all
possible such partitions.

- **Input:** `s` (`1 ≤ |s| ≤ 16`, lowercase letters).
- **Output:** list of partitions (each a list of strings).

## Example

```text
Input:  s = "aab"
Output: [["a","a","b"], ["aa","b"]]

Input:  s = "a"
Output: [["a"]]
```

## Approach

**Intuition:** the first piece must be a palindromic prefix `s[0..j]`. Choose one, then partition
the rest the same way; when the start index reaches the end, the current list of pieces is a full
answer. Palindrome checks are repeated many times, so precompute `isPal[i][j]` once with DP:
`s[i..j]` is a palindrome if `s[i] == s[j]` and the inside `s[i+1..j-1]` is one too.

Brute force: try all `2^(n-1)` ways to cut the string and check every piece, `O(2^n · n)`. The
backtracking below is the same bound but prunes non-palindromic prefixes immediately.

1. Fill `isPal[i][j]` for `i` from `n-1` down to `0`, `j` from `i` up: `s[i]==s[j] && (j - i < 2 || isPal[i+1][j-1])`.
2. `dfs(start)`: if `start == n`, record a copy of `path`.
3. For `end` in `start … n-1`: if `isPal[start][end]`, push `s.substr(start, end-start+1)`, `dfs(end+1)`, pop.

## Dry Run

`s = "aab"`

| start | path before | palindromic prefixes | action |
|-------|-------------|----------------------|--------|
| 0 | [] | "a", "aa" ("aab" no) | try "a" |
| 1 | [a] | "a" ("ab" no) | try "a" |
| 2 | [a,a] | "b" | try "b" |
| 3 | [a,a,b] | - | **record** |
| 0 | [] | (second choice) | try "aa" |
| 2 | [aa] | "b" | → **record [aa,b]** |

## Complexity

- **Time:** `O(n · 2^n)`: up to `2^(n-1)` partitions, each copied in `O(n)`; the DP table is `O(n²)`.
- **Space:** `O(n²)` for `isPal`, `O(n)` recursion and path (excluding output).

## Edge Cases

- Single character → one partition.
- All same letters (`"aaaa"`) → maximum number of partitions, `2^(n-1)`.
- No palindrome longer than 1 (`"abc"`) → exactly one partition of single letters.

## Tips & Tricks

- Recognize it: "split a string so every part satisfies X, return all splits" → prefix backtracking.
- Precompute the palindrome table; checking with two pointers inside the recursion is slower.
- Fill `isPal` with `i` going **downward** so `isPal[i+1][j-1]` is ready when needed.
- Same skeleton as Word Break II (#127): the only difference is the "is this piece valid?" test.

## Interview Follow-ups

- Palindrome Partitioning II: minimum number of cuts (LeetCode 132, `O(n²)` DP).
- Count partitions instead of listing them.
- Partition into exactly `k` palindromes, or with the fewest character changes (LeetCode 1278).
