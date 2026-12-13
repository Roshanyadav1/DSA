---
title: "Print all permutations of a string"
number: 115
slug: 115-print-all-permutations-of-a-string
level: Basic
related: dsa/08-recursion-backtracking/problems/02-permutations
difficulty: Medium
patterns: [backtracking, recursion]
link: https://www.geeksforgeeks.org/problems/permutations-of-a-given-string2041/1
---

> 📖 Full deep-dive with more approaches: [Permutations](../../../dsa/08-recursion-backtracking/problems/02-permutations/)

## Problem

Given a string `s` (it may contain repeated characters), print every **distinct** permutation of
its characters in lexicographic (dictionary) order.

- **Input:** string `s`, `1 ≤ |s| ≤ 8`.
- **Output:** all unique rearrangements of `s`, sorted.

## Example

```text
Input:  s = "ABC"
Output: ABC ACB BAC BCA CAB CBA

Input:  s = "AAB"
Output: AAB ABA BAA
```

## Approach

**Intuition:** build the answer one position at a time. At each position, try every character
that has not been used yet, recurse, then undo the choice (choose → explore → un-choose). To avoid
printing `AAB` twice, sort the string first and, among equal characters, only allow them to be
used **left to right**: skip `s[i]` if it equals `s[i-1]` and `s[i-1]` is not currently used.

Brute force: generate all `n!` orderings and dedupe with a `set<string>`, `O(n · n! · log)`.

1. Sort `s` (gives lexicographic output and groups duplicates).
2. `dfs(path)`: if `path.size() == n`, record it.
3. For each `i`: skip if `used[i]`, or if `i > 0 && s[i] == s[i-1] && !used[i-1]`.
4. Mark `used[i]`, append `s[i]`, recurse, pop, unmark.

## Dry Run

`s = "AAB"` (sorted already; indices A0 A1 B2)

| depth | path | choice | note |
|-------|------|--------|------|
| 0 | "" | A0 | |
| 1 | "A" | A1 | allowed: A0 is used |
| 2 | "AA" | B2 | record **AAB** |
| 1 | "A" | B2 | |
| 2 | "AB" | A1 | record **ABA** |
| 0 | "" | A1 | skipped: equals A0 and A0 unused |
| 0 | "" | B2 | → A0, A1 → record **BAA** |

## Complexity

- **Time:** `O(n · n!)`, up to `n!` leaves, each copied in `O(n)`.
- **Space:** `O(n)` for recursion, `path`, and `used` (excluding the output).

## Edge Cases

- Single character → one permutation.
- All characters equal (`"AAA"`) → exactly one permutation.
- Output must be sorted: sorting the input first guarantees it.

## Tips & Tricks

- Recognize it: "all arrangements / orderings" → permutation backtracking (`n` branches per level).
- The duplicate-skip rule `s[i]==s[i-1] && !used[i-1]` only works on a **sorted** input.
- Shortcut in C++: `sort(s)`, then `do { … } while (next_permutation(s.begin(), s.end()));` already
  skips duplicates.
- Common mistake: forgetting to undo `used[i]` after the recursive call.

## Interview Follow-ups

- Next permutation in place, `O(n)` (LeetCode 31).
- K-th permutation without enumerating (factorial number system, LeetCode 60).
- Count distinct permutations: `n! / (c1! · c2! · …)`.
