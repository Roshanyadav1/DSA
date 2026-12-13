---
title: "Word Break Problem (DP)"
number: 225
slug: 225-word-break-problem
level: Advanced
difficulty: Medium
patterns: [1d-dp, string-dp, hashing]
link: https://leetcode.com/problems/word-break/
---

## Problem

Given a string `s` and a dictionary `wordDict`, return `true` if `s` can be split into a
sequence of one or more dictionary words (words may be reused).

- **Input:** string `s`, list of words `wordDict`
- **Output:** `true` / `false`

## Example

```text
Input:  s = "leetcode", wordDict = ["leet", "code"]
Output: true     ("leet" + "code")

Input:  s = "catsandog", wordDict = ["cats", "dog", "sand", "and", "cat"]
Output: false
```

## Approach

Think about the **last word** of a valid split of the prefix `s[0..i)`: it is some dictionary
word `s[j..i)`, and the part before it, `s[0..j)`, must itself be breakable. Many different
splits share the same prefixes, so remembering "is this prefix breakable?" avoids the
exponential re-checking.

**Brute force:** try every first word recursively, O(2ⁿ) in the worst case (`"aaaa…ab"`).

**DP formulation**
- **State:** `dp[i]` = true if the prefix `s[0..i)` (length `i`) can be segmented.
- **Transition:** `dp[i] = true` if some `j < i` has `dp[j]` true and `s.substr(j, i-j)` in the dictionary.
- **Base case:** `dp[0] = true` (empty prefix).
- **Fill order:** `i = 1 … n`. Answer `dp[n]`.

**Recursion → memo → tabulation**
1. Recursion `f(start)` = can `s[start..]` be segmented? Try each word-prefix and recurse.
2. Memoize `f(start)` → O(n) states.
3. Tabulate `dp[i]` as above; limit `i - j` to the longest dictionary word to save time.

## Dry Run

`s = "leetcode"`, dict `{leet, code}`:

| i | prefix | split found | dp[i] |
|---|--------|-------------|-------|
| 0 | "" | base | T |
| 1–3 | l, le, lee | none | F |
| 4 | leet | dp[0] + "leet" | **T** |
| 5–7 | leetc … leetcod | none | F |
| 8 | leetcode | dp[4] + "code" | **T** |

## Complexity

- **Time:** O(n² · L) worst case: n² (j, i) pairs and substring hashing up to length L
  (O(n · L · L) when `i - j` is capped at the max word length L).
- **Space:** O(n) for `dp` plus the hash set of words.

## Edge Cases

- Words can be reused: `"aaaa"` with `["a"]` → true.
- A dictionary word longer than `s` is just never matched.
- `"catsandog"`: "dog" exists but "og"/"sandog" paths fail, so local matches aren't enough.

## Tips & Tricks

- "Can a string be split into dictionary pieces?" → `dp[i]` over prefixes + hash set.
- `dp[0] = true` is the seed; without it nothing ever becomes true.
- Break out of the inner loop as soon as `dp[i]` becomes true.
- A trie lets you walk forward from each `j` and check all words starting there in one pass.

## Interview Follow-ups

- Word Break II (LeetCode 140): return all sentences → memoized backtracking.
- Minimum number of words in the split: `dp[i] = min(dp[j] + 1)`.
- Concatenated Words (LeetCode 472): run word break for each word against the others.
- Count the number of ways to split: `||` becomes `+`.
