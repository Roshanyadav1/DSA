---
title: "Word Break II (backtracking)"
number: 127
slug: 127-word-break-ii
level: Advanced
difficulty: Hard
patterns: [backtracking, memoization, string]
link: https://leetcode.com/problems/word-break-ii/
---

## Problem

Given a string `s` and a dictionary `wordDict`, insert spaces into `s` so that every piece is a
dictionary word. Return **all** such sentences (any order). Dictionary words may be reused.

- **Input:** `s` (`1 ≤ |s| ≤ 20`), `wordDict` (distinct words, length `1 … 10`).
- **Output:** list of sentences.

## Example

```text
Input:  s = "catsanddog", wordDict = ["cat","cats","and","sand","dog"]
Output: ["cat sand dog", "cats and dog"]

Input:  s = "pineapplepenapple", wordDict = ["apple","pen","applepen","pine","pineapple"]
Output: ["pine apple pen apple", "pine applepen apple", "pineapple pen apple"]

Input:  s = "catsandog", same first dictionary
Output: []
```

## Approach

**Intuition:** the first word of any sentence must be some dictionary word that is a **prefix** of
`s`. Choose it, then solve the same problem for the rest of the string, and glue the chosen word in
front of each sentence of the rest. The same suffix can be reached by different prefixes
(`"cat"+"sand"…` and `"cats"+"and"…` both lead to `"dog"`), so caching `suffix start → its sentences`
avoids recomputing.

Brute force: plain backtracking over all split points, `O(2^n)` splits each checked in `O(n)`.

1. Put the dictionary in an `unordered_set`.
2. `solve(i)` returns all sentences for `s[i..]`; `solve(n) = [""]` (one empty sentence).
3. If `memo` has `i`, return it.
4. For each end `j` in `i+1 … n`: if `s[i..j)` is a word, for each sentence `rest` in `solve(j)`,
   add `word` (if `rest` is empty) or `word + " " + rest`.
5. Store and return. Answer = `solve(0)`.

## Dry Run

`s = "catsanddog"`

| i | suffix | words that are prefixes | sentences returned |
|---|--------|-------------------------|--------------------|
| 10 | "" | - | [""] |
| 7 | "dog" | dog | ["dog"] |
| 4 | "anddog" | and | ["and dog"] |
| 3 | "sanddog" | sand | ["sand dog"] |
| 0 | "catsanddog" | cat → solve(3), cats → solve(4) | ["cat sand dog", "cats and dog"] |

## Complexity

- **Time:** `O(2^n · n)` worst case, because the **output** itself can be exponential (e.g. `s = "aaaa…"`, dict `["a","aa","aaa"]`).
  Memoization makes each suffix computed once.
- **Space:** `O(2^n · n)` for stored sentences in the worst case, `O(n)` recursion.

## Edge Cases

- No valid segmentation → empty list (the memo returns `[]` for dead suffixes, pruning quickly).
- One word equals the whole string.
- Heavily repetitive inputs (`"aaaaaaa"`) generate many sentences; that's expected.

## Tips & Tricks

- Recognize it: "return **all** ways to split a string into valid pieces" → prefix backtracking + memo on start index.
- Word Break I (just yes/no) is a 1-D DP; Word Break II needs the actual sentences, so it's backtracking.
- Optional pruning: first run Word Break I's DP; if `s` is not breakable, return `[]` instantly.
- Limit `j` to `i + maxWordLength` to cut useless substring checks.
- Common mistake: adding a trailing space when `rest` is empty.

## Interview Follow-ups

- Word Break I: can it be segmented at all? (LeetCode 139, DP).
- Count the number of segmentations (DP with counts).
- Concatenated Words (LeetCode 472): words formed from other words in the list.
- Use a Trie instead of a hash set for faster prefix matching.
