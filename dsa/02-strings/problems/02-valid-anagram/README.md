---
title: Valid Anagram
slug: valid-anagram
difficulty: Easy
order: 2
patterns: [string, frequency-count, hashing]
companies: [Amazon, Bloomberg, Uber, Microsoft]
leetcode: https://leetcode.com/problems/valid-anagram/
---

## Problem

Given two strings `s` and `t`, return `true` if `t` is an **anagram** of `s` — i.e. `t` uses exactly
the same letters, the same number of times, possibly in a different order.

## Examples

```text
Input:  s = "anagram", t = "nagaram"
Output: true
```

```text
Input:  s = "rat", t = "car"
Output: false
Explanation: 't' vs 'c' — the letter counts differ.
```

```text
Input:  s = "a", t = "ab"
Output: false
Explanation: different lengths can never be anagrams.
```

## Constraints

- `1 ≤ s.length, t.length ≤ 5 · 10⁴`
- `s` and `t` consist of lowercase English letters.

## Intuition

Order doesn't matter, only **how many of each letter** → compare frequency tables. Since there are
only 26 lowercase letters, a plain `int cnt[26]` is a perfect (and fastest) hash map.

```
 s = "anagram"   +1 for each letter       t = "nagaram"   -1 for each letter
     a n a g r a m                             n a g a r a m

 letter:  a  g  m  n  r
 after s: 3  1  1  1  1
 after t: 0  0  0  0  0   -> all zero -> anagram
```

## Approach 1: Brute Force

Sort both strings and compare: anagrams become identical after sorting. O(n log n) time,
O(1)–O(n) space depending on whether you may modify the inputs. Simple and often acceptable.

## Approach 2: Optimal

1. If lengths differ → false.
2. `int cnt[26] = {0}`.
3. For `i = 0..n-1`: `cnt[s[i]-'a']++`, `cnt[t[i]-'a']--`.
4. If any `cnt[k] != 0` → false; else true.

## Dry Run

`s = "rat"`, `t = "car"`

| i | s[i] | t[i] | cnt changes | non-zero counters after |
|---|---|---|---|---|
| 0 | r | c | r+1, c−1 | r:1, c:−1 |
| 1 | a | a | a+1, a−1 | r:1, c:−1 |
| 2 | t | r | t+1, r−1 | c:−1, t:1 |
| check | — | — | c = −1 ≠ 0 | **false** |

## Complexity

- **Time:** O(n) — one pass plus a 26-step check.
- **Space:** O(1) — fixed 26 counters (O(k) for an alphabet of size k).

## Edge Cases

- Different lengths → false immediately (also prevents counting mismatches).
- Same string → true.
- Repeated letters (`"aacc"` vs `"ccac"`) → counts must match exactly → false.

## Follow-ups & Interview Tips

- **Unicode / arbitrary characters:** switch to `unordered_map<char32_t,int>` (or `int[256]` for bytes).
- **Group anagrams:** use the sorted string or the 26-count signature as a hash-map key.
- **Find all anagrams in a string / Permutation in String:** sliding window of size `|p|` with the
  same count array.
- Mention both solutions and their trade-off (sorting is shorter to write; counting is faster).

## Related Problems

- [Group Anagrams](../../../03-hashing/problems/03-group-anagrams/)
- [Find All Anagrams in a String](https://leetcode.com/problems/find-all-anagrams-in-a-string/)
- [Permutation in String](https://leetcode.com/problems/permutation-in-string/)
- [Ransom Note](https://leetcode.com/problems/ransom-note/)
