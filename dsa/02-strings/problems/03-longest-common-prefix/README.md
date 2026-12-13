---
title: Longest Common Prefix
slug: longest-common-prefix
difficulty: Easy
order: 3
patterns: [string, vertical-scan]
companies: [Google, Amazon, Adobe, Apple]
leetcode: https://leetcode.com/problems/longest-common-prefix/
---

## Problem

Given an array of strings `strs`, return the longest string that is a **prefix of every** string in
the array. If there is none, return `""`.

## Examples

```text
Input:  strs = ["flower", "flow", "flight"]
Output: "fl"
```

```text
Input:  strs = ["dog", "racecar", "car"]
Output: ""
Explanation: the first characters already differ.
```

```text
Input:  strs = ["interview", "internet", "interval", "internal"]
Output: "inter"
```

## Constraints

- `1 ≤ strs.length ≤ 200`
- `0 ≤ strs[i].length ≤ 200`
- `strs[i]` consists of lowercase English letters.

## Intuition

Line the strings up and read **column by column**. The prefix grows while every string has the
same character in the current column; the first column where any string differs (or ends) is
where the prefix stops.

```
 col:      0  1  2  3  4  5
 flower    f  l  o  w  e  r
 flow      f  l  o  w
 flight    f  l  i  g  h  t
           ✓  ✓  ✗  <- 'o' vs 'i' mismatch at column 2
 answer = "fl"
```

The answer can never be longer than the **shortest** string.

## Approach 1: Brute Force

**Horizontal scan:** start with `prefix = strs[0]`; for each next string, shorten `prefix` until
it is a prefix of that string. O(S) where S = total characters, but `substr` copies can add
overhead. It's actually fine; the vertical scan just stops earlier on mismatches.

Another neat trick: **sort** the array; the LCP of the whole array equals the LCP of the first and
last strings (lexicographically farthest apart). O(S log n).

## Approach 2: Optimal

**Vertical scan:**

1. For `i = 0, 1, 2, …` up to `strs[0].size() − 1`:
   1. Let `c = strs[0][i]`.
   2. For every other string `s`: if `i == s.size()` or `s[i] != c` → return `strs[0].substr(0, i)`.
2. If the loop finishes, `strs[0]` itself is the prefix.

## Dry Run

`strs = ["flower", "flow", "flight"]`

| i | c = strs[0][i] | "flow"[i] | "flight"[i] | all match? | prefix so far |
|---|---|---|---|---|---|
| 0 | f | f | f | ✓ | "f" |
| 1 | l | l | l | ✓ | "fl" |
| 2 | o | o | i | ✗ | return **"fl"** |

## Complexity

- **Time:** O(S) worst case, where S is the sum of all string lengths (when all strings are
  equal). More precisely O(n · m) with `m` = length of the answer + 1.
- **Space:** O(1) extra (the returned string aside).

## Edge Cases

- One string → the string itself.
- An empty string in the array → `""`.
- One string is a prefix of another (`["ab", "a"]`) → stop when a string ends (`i == s.size()`).
- No common first character → `""`.

## Follow-ups & Interview Tips

- **Many queries on the same set** → build a **Trie**; the LCP is the path from the root while
  nodes have exactly one child and aren't word ends.
- **Divide and conquer**: LCP(left half) ∩ LCP(right half) — same complexity, parallelisable.
- **Binary search on length** with a prefix check: O(S log m).
- Point out the `i == s.size()` check — it's the most common bug.

## Related Problems

- [Implement Trie (Prefix Tree)](https://leetcode.com/problems/implement-trie-prefix-tree/)
- [Longest Common Prefix (GFG)](https://www.geeksforgeeks.org/problems/longest-common-prefix-in-an-array5129/1)
- [Find the Length of the Longest Common Prefix](https://leetcode.com/problems/find-the-length-of-the-longest-common-prefix/)
- [Valid Anagram](../02-valid-anagram/)
