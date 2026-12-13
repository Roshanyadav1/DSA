---
title: "Word Break problem"
number: 62
slug: 062-word-break-problem
level: Advanced
difficulty: Medium
patterns: [dynamic-programming, hashing]
link: https://leetcode.com/problems/word-break/
---

## Problem

Given a string `s` and a dictionary `wordDict`, return `true` if `s` can be split into a sequence of one
or more dictionary words (words may be reused), otherwise `false`.

- **Input:** `s` (`1 ≤ |s| ≤ 300`), `wordDict` (`1 ≤ k ≤ 1000` words, each length `1..20`).
- **Output:** `true` / `false`.

## Example

```text
Input:  s = "leetcode", wordDict = ["leet","code"]
Output: true     ("leet" + "code")

Input:  s = "catsandog", wordDict = ["cats","dog","sand","and","cat"]
Output: false
```

## Approach

**Intuition:** a prefix `s[0..i)` is breakable if it ends with some dictionary word `s[j..i)` **and**
the part before it, `s[0..j)`, is itself breakable. That's an overlapping-subproblem recurrence on
prefix length, so DP. Plain recursion re-solves the same suffixes exponentially many times.

Brute force: try every first word recursively, O(2ⁿ) in the worst case (`"aaaa...b"`).

Optimal (bottom-up DP on prefixes):

1. Put the words in an `unordered_set`; let `maxLen` = longest word.
2. `dp[0] = true` (the empty prefix).
3. For `i = 1..n`, for `j` from `i-1` down to `max(0, i - maxLen)`:
   if `dp[j]` and `s.substr(j, i-j)` is in the set, set `dp[i] = true` and break.
4. Return `dp[n]`.

## Dry Run

`s = "leetcode"`, dict = {leet, code}

| i | prefix | split found | dp[i] |
|---|---|---|---|
| 0 | "" | base | T |
| 1-3 | l, le, lee | none | F |
| 4 | leet | dp[0] + "leet" | **T** |
| 5-7 | leetc.. | none (dp[4]+"c","co","cod" not words) | F |
| 8 | leetcode | dp[4] + "code" | **T** |

## Complexity

- **Time:** O(n · L · L), with `n` end positions, up to `L = maxLen` starts each, and an O(L) substring hash.
- **Space:** O(n + total dictionary size) for `dp` and the set.

## Edge Cases

- Word reuse is allowed: `"aaaa"` with `["a"]` gives `true`.
- A matching prefix that leads to a dead end (`"catsandog"`): DP explores all splits, not just greedy.
- Dictionary words longer than `s` are simply never matched.
- Single-character string: true iff that character is a word.

## Tips & Tricks

- "Can the string be segmented / split into valid pieces?" means **DP over prefixes** (`dp[i]` = first `i` chars OK).
- Greedy (take the longest/shortest match) fails; always mention why with `"catsandog"`-style examples.
- Limit `j` to `i - maxLen` to cut the inner loop; break as soon as `dp[i]` is true.
- Top-down with memo on the start index is equally valid and often easier to explain.

## Interview Follow-ups

- **Word Break II** (LeetCode 140): return all sentences (backtracking + memo of results).
- Minimum number of words needed (DP with `min` instead of `or`).
- Large dictionaries: use a Trie and walk forward from each reachable `j`.
- Concatenated words (LeetCode 472): word break for each word against the rest.
