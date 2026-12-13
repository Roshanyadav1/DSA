---
title: "Count distinct substrings"
number: 69
slug: 069-count-distinct-substrings
level: Advanced
difficulty: Hard
patterns: [trie, suffix-structures]
link: https://www.geeksforgeeks.org/problems/count-of-distinct-substrings/1
---

## Problem

Given a string `s`, count how many **distinct** non-empty substrings it has. (Some versions also count
the empty string; then add 1.)

- **Input:** a string `s` (lowercase, `|s| ≤ 1000` for the Trie method).
- **Output:** the number of distinct non-empty substrings.

## Example

```text
Input:  s = "ababa"
Output: 9     (a, b, ab, ba, aba, bab, abab, baba, ababa)

Input:  s = "aaa"
Output: 3     (a, aa, aaa)
```

## Approach

**Intuition:** every substring is a **prefix of some suffix**. If we insert every suffix into a Trie,
each Trie node (other than the root) corresponds to exactly one distinct prefix-of-a-suffix, that is,
one distinct substring. Duplicates collapse onto the same path automatically. So the answer is the
number of nodes created.

Brute force: put all O(n²) substrings into a `set<string>`, O(n³) time and memory.

Trie of suffixes:

1. Create a root. `count = 0`.
2. For each start `i`: walk from the root over `s[i], s[i+1], ...`; whenever a child is missing, create
   it and `count++`.
3. Return `count` (`+1` if the empty string counts).

For large `n` (10⁵), use a **suffix array + LCP**: `n(n+1)/2 - Σ LCP[i]` (see #70).

## Dry Run

`s = "aba"`

| suffix | path | new nodes | total |
|---|---|---|---|
| "aba" | a → b → a | a, ab, aba | 3 |
| "ba" | b → a | b, ba | 5 |
| "a" | a (exists) | none | 5 |

Distinct substrings: a, ab, aba, b, ba = **5**.

## Complexity

- **Time:** O(n²), each of `n` suffixes walks up to `n` characters.
- **Space:** O(n²) Trie nodes in the worst case (all substrings distinct), with 26 pointers each.

## Edge Cases

- Single character: `1`.
- All same characters (`"aaaa"`): `n` (one per length).
- All distinct characters: `n(n+1)/2`.
- Clarify whether the empty string should be counted.

## Tips & Tricks

- "Distinct substrings" means **substring = prefix of a suffix**; a Trie of suffixes deduplicates.
- Counting new nodes is all you need; no end-of-word flags.
- Memory is the bottleneck (26 pointers × n² nodes); use `array<int,26>` children in a vector pool.
- Know the suffix array formula `n(n+1)/2 - ΣLCP` for the large-input version.

## Interview Follow-ups

- Count distinct substrings of length exactly `k` (rolling hash into a set).
- Distinct palindromic substrings (palindromic tree / expand + hash set).
- `n = 10⁵`: suffix array + Kasai LCP, or a suffix automaton (`Σ len[v] - len[link[v]]`).
- k-th lexicographically smallest distinct substring (DFS over the Trie with subtree counts).
