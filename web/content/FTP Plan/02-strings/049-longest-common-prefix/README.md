---
title: "Longest common prefix"
number: 49
slug: 049-longest-common-prefix
level: Basic
related: dsa/02-strings/problems/03-longest-common-prefix
difficulty: Easy
patterns: [vertical-scan, string]
link: https://leetcode.com/problems/longest-common-prefix/
---

> 📖 Full deep-dive with more approaches: [Longest Common Prefix](../../../dsa/02-strings/problems/03-longest-common-prefix/)

## Problem

Given an array of strings `strs`, return the longest string that is a prefix of **every** string in
the array, or `""` if there is none.

- **Input:** `strs` (`1 ≤ n ≤ 200`, each of length `0..200`, lowercase).
- **Output:** the common prefix.

## Example

```text
Input:  strs = ["flower", "flow", "flight"]
Output: "fl"

Input:  strs = ["dog", "racecar", "car"]
Output: ""
```

## Approach

**Intuition:** line the strings up and read **column by column**. The prefix grows while every string
has the same character in the current column; the first column where any string differs **or ends**
is where it stops. The answer can never be longer than the shortest string.

Alternative: sort the array; the LCP of all strings equals the LCP of the first and last strings,
O(S log n).

Vertical scan:

1. For `i = 0..|strs[0]|-1`, let `c = strs[0][i]`.
2. For every other string `s`: if `i == |s|` or `s[i] != c`, return `strs[0].substr(0, i)`.
3. If the loop finishes, return `strs[0]`.

## Dry Run

`strs = ["flower", "flow", "flight"]`

| i | c | "flow"[i] | "flight"[i] | match? | prefix |
|---|---|---|---|---|---|
| 0 | f | f | f | ✓ | "f" |
| 1 | l | l | l | ✓ | "fl" |
| 2 | o | o | i | ✗ | return **"fl"** |

## Complexity

- **Time:** O(S) worst case, where S is the total number of characters (it stops at the first mismatch).
- **Space:** O(1) extra besides the returned string.

## Edge Cases

- One string: it's its own prefix.
- An empty string anywhere gives `""`.
- One string is a prefix of another (`["ab", "a"]`): stop when a string ends.
- No common first character gives `""`.

## Tips & Tricks

- "Common prefix of many strings" means a **vertical scan**, or a **Trie** for repeated queries.
- Always check `i == s.size()` before reading `s[i]`.
- The sort trick is easy to remember: after sorting, the extremes differ the most.
- Return `substr(0, i)` rather than building the prefix char by char.

## Interview Follow-ups

- Many queries against the same set: build a Trie and walk while a node has exactly one child.
- Longest common **suffix** (reverse each string, or scan from the end).
- Divide and conquer: LCP(left half) with LCP(right half), O(S).
- Binary search on the prefix length, O(S log m).
