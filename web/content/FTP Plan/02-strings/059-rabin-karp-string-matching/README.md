---
title: "Rabin-Karp string matching"
number: 59
slug: 059-rabin-karp-string-matching
level: Intermediate
difficulty: Medium
patterns: [rolling-hash, pattern-matching]
link: https://www.geeksforgeeks.org/rabin-karp-algorithm-for-pattern-searching/
---

## Problem

Given a text `txt` and a pattern `pat`, return every index where `pat` occurs in `txt`, using the
Rabin-Karp **rolling hash** algorithm.

- **Input:** strings `txt` (length `n`) and `pat` (length `m`).
- **Output:** all starting indices of `pat` in `txt` (0-based).

## Example

```text
Input:  txt = "GEEKSFORGEEKS", pat = "GEEK"
Output: [0, 8]

Input:  txt = "AABAACAADAABAABA", pat = "AABA"
Output: [0, 9, 12]
```

## Approach

**Intuition:** comparing `pat` with every window costs O(m) each. Instead, turn each window into a
number (a **polynomial hash** in base `B` mod a prime `M`) and compare numbers in O(1). The trick is
that the next window's hash can be computed from the current one in O(1), by removing the leading
character and adding the new trailing character, like sliding a number's digits:

`h(next) = (h(cur) - txt[i] · B^(m-1)) · B + txt[i+m]   (mod M)`

Equal hashes **might** be a collision, so verify with a direct comparison before reporting.

Brute force: compare `pat` at every index, O(n · m).

1. Precompute `power = B^(m-1) mod M`, the hash of `pat`, and the hash of `txt[0..m-1]`.
2. For each window start `i = 0..n-m`:
   1. If the hashes match **and** `txt.compare(i, m, pat) == 0`, record `i`.
   2. Roll: `h = ((h - txt[i]·power) · B + txt[i+m]) mod M`, keeping it non-negative.

## Dry Run

Small example with `B = 10`, `M = 101`, digits as values: `txt = "31415"`, `pat = "14"`, `hash(pat) = 14`

| i | window | hash | match? |
|---|---|---|---|
| 0 | 31 | 31 | no |
| 1 | 14 | (31 - 3·10)·10 + 4 = 14 | **yes, verify, record 1** |
| 2 | 41 | (14 - 1·10)·10 + 1 = 41 | no |
| 3 | 15 | (41 - 4·10)·10 + 5 = 15 | no |

## Complexity

- **Time:** O(n + m) expected; O(n · m) worst case if many hash collisions force verification.
- **Space:** O(1) besides the output.

## Edge Cases

- `m > n`: no matches.
- `m == n`: a single window.
- Overlapping matches (`"AAAA"`, `"AA"` gives `[0,1,2]`) are all reported.
- Negative values after subtraction: add `M` before taking `% M`.

## Tips & Tricks

- "Find a substring / compare many substrings fast" means think **rolling hash**.
- Use `long long` and a large prime (`1e9+7`) to avoid overflow and reduce collisions; double hashing is safer.
- Always verify on hash match, unless the problem explicitly allows probabilistic answers.
- The same rolling-hash idea powers longest duplicate substring and repeated DNA sequences.

## Interview Follow-ups

- Search for **many** patterns of the same length at once (hash set of pattern hashes).
- Longest duplicate substring (LeetCode 1044): binary search on length + rolling hash.
- Repeated DNA sequences (LeetCode 187): fixed length-10 rolling hash / bitmask.
- Compare with KMP (#60): deterministic O(n + m), no collisions.
