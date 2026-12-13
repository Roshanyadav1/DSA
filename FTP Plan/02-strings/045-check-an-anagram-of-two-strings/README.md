---
title: "Check an anagram of two strings"
number: 45
slug: 045-check-an-anagram-of-two-strings
level: Basic
related: dsa/02-strings/problems/02-valid-anagram
difficulty: Easy
patterns: [frequency-count, hashing]
link: https://leetcode.com/problems/valid-anagram/
---

> 📖 Full deep-dive with more approaches: [Valid Anagram](../../../dsa/02-strings/problems/02-valid-anagram/)

## Problem

Given two lowercase strings `s` and `t`, return `true` if `t` is an anagram of `s`, meaning it uses
exactly the same letters with exactly the same counts, in any order.

- **Input:** strings `s`, `t` (lowercase English letters).
- **Output:** `true` / `false`.

## Example

```text
Input:  s = "anagram", t = "nagaram"
Output: true

Input:  s = "rat", t = "car"
Output: false
```

## Approach

**Intuition:** order doesn't matter, only **how many of each letter**, so compare frequency tables.
With 26 letters, `int cnt[26]` is the fastest possible hash map. Add for `s`, subtract for `t`, and
an anagram leaves every counter at zero.

Brute force: sort both strings and compare, O(n log n).

1. If lengths differ, return `false`.
2. For each `i`: `cnt[s[i]-'a']++`, `cnt[t[i]-'a']--`.
3. If any counter is non-zero, return `false`, else `true`.

## Dry Run

`s = "rat"`, `t = "car"`

| i | s[i] | t[i] | non-zero counters after |
|---|---|---|---|
| 0 | r | c | r:1, c:-1 |
| 1 | a | a | r:1, c:-1 |
| 2 | t | r | c:-1, t:1 |
| check | | | c ≠ 0, so **false** |

## Complexity

- **Time:** O(n), one pass plus a 26-step check.
- **Space:** O(1), a fixed 26 counters.

## Edge Cases

- Different lengths: `false` immediately.
- Identical strings: `true`.
- Same letters, different counts (`"aacc"` vs `"ccac"`): `false`.

## Tips & Tricks

- "Same characters, any order" means **compare counts**, not positions.
- Use one array with `+`/`-` instead of two arrays; it's less code and a single final check.
- Don't forget the length check; without it `"a"` vs `"ab"` would be silently mishandled.
- For non-lowercase input, switch to `int cnt[256]` or an `unordered_map`.

## Interview Follow-ups

- Group anagrams (#53): use the sorted word or the count signature as a map key.
- Find all anagram start indices of `p` in `s` (fixed-size sliding window with the same counts).
- Minimum number of character changes to make two strings anagrams (sum of positive differences).
