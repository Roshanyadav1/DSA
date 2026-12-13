---
title: "Z-Algorithm / KMP Pattern Searching"
number: 60
slug: 060-z-algorithm-kmp-pattern-searching
level: Intermediate
visualizer: kmp
difficulty: Medium
patterns: [kmp, z-algorithm, pattern-matching]
link: https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/
---

## Problem

Given a text `txt` (length `n`) and a pattern `pat` (length `m`), find **all** occurrences of `pat` in
`txt` in guaranteed O(n + m) time, using KMP (prefix function) or the Z-algorithm.

- **Input:** strings `txt`, `pat`.
- **Output:** all starting indices of `pat` in `txt`.

## Example

```text
Input:  txt = "ababcabcabababd", pat = "ababd"
Output: [10]

Input:  txt = "aaaaa", pat = "aa"
Output: [0, 1, 2, 3]
```

## Approach

**Intuition:** the naive search restarts from scratch after a mismatch and re-reads characters it has
already matched. KMP precomputes, for every prefix of the pattern, the length of its longest proper
prefix that is **also a suffix** (`lps`). After a mismatch we already know the last `j` characters
matched `pat[0..j-1]`, so we can continue from `lps[j-1]` instead of 0, and the text pointer **never
moves back**.

Brute force: try every start and compare, O(n · m).

**KMP:**

1. Build `lps`: `len = 0`; for `i = 1..m-1`: while `len > 0` and `pat[i] != pat[len]`, `len = lps[len-1]`;
   if equal, `len++`; `lps[i] = len`.
2. Search: `j = 0`; for each `i` in `txt`: while `j > 0` and `txt[i] != pat[j]`, `j = lps[j-1]`; if equal,
   `j++`; if `j == m`, record `i - m + 1` and set `j = lps[j-1]`.

**Z-algorithm (alternative):** build `S = pat + '$' + txt`; `Z[i]` = length of the longest substring
starting at `i` that matches a prefix of `S`. Every `i` with `Z[i] == m` is a match at `i - m - 1`.
It reuses a window `[l, r]` (the rightmost prefix-match found) to compute each `Z[i]` in amortized O(1).

## Dry Run

`lps` for `pat = "ababd"`

| i | pat[i] | len before | action | lps[i] |
|---|---|---|---|---|
| 0 | a | - | base | 0 |
| 1 | b | 0 | b ≠ a | 0 |
| 2 | a | 0 | a = a, len 1 | 1 |
| 3 | b | 1 | b = b, len 2 | 2 |
| 4 | d | 2 | d ≠ a, fall back to lps[1]=0; d ≠ a | 0 |

In the search, a mismatch at `j = 4` (`'c'` vs `'d'`) jumps `j` to `lps[3] = 2`: the text's last
`"ab"` is already matched, so it's not re-read.

## Complexity

- **Time:** O(n + m). `j` increases at most once per text character, so total fallbacks are bounded by `n`
  (same argument for `lps`). Z-algorithm is also O(n + m).
- **Space:** O(m) for `lps` (O(n + m) for the Z array).

## Edge Cases

- `m > n`: no match.
- Overlapping matches (`"aaaaa"`, `"aa"`): reset `j = lps[m-1]` after a match, not 0.
- Empty pattern: by convention matches at 0 (LeetCode 28 returns 0).
- The Z separator `'$'` must not appear in either string.

## Tips & Tricks

- "Find pattern in text in linear time" or "longest prefix that is also a suffix" means **KMP / lps**.
- `lps` uses **proper** prefixes: `lps[0]` is always 0.
- The fallback is `j = lps[j-1]`, not `lps[j]`, the most common off-by-one.
- Z is often easier to remember: concatenate, compute Z, look for `Z[i] == m`.
- `pat + '#' + txt` with the prefix function also works (look for `lps == m`).

## Interview Follow-ups

- Shortest palindrome (LeetCode 214): `lps` of `s + '#' + reverse(s)`.
- Repeated substring pattern (LeetCode 459): `n % (n - lps[n-1]) == 0`.
- Count occurrences of each prefix in the string (prefix function counting).
- Multiple patterns at once: Aho-Corasick (KMP on a Trie).
