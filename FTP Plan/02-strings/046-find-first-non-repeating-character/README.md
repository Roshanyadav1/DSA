---
title: "Find first non-repeating character"
number: 46
slug: 046-find-first-non-repeating-character
level: Basic
difficulty: Easy
patterns: [frequency-count, hashing]
link: https://leetcode.com/problems/first-unique-character-in-a-string/
---

## Problem

Given a string `s` of lowercase letters, find the **first** character that appears exactly once and
return its index. Return `-1` if every character repeats.

- **Input:** a string `s` (`1 ≤ |s| ≤ 10⁵`, lowercase).
- **Output:** the index of the first unique character, or `-1`.

## Example

```text
Input:  s = "leetcode"
Output: 0        ('l' appears once)

Input:  s = "loveleetcode"
Output: 2        ('v')

Input:  s = "aabb"
Output: -1
```

## Approach

**Intuition:** "is this character unique?" depends on the **whole** string, so you can't decide on the
first pass. Count first, then decide: pass 1 builds a frequency table, and pass 2 walks the string
**in original order** and returns the first index whose count is 1. Walking the string (not the
table) is what guarantees "first".

Brute force: for each `i`, scan the whole string to count `s[i]`, O(n²).

Optimal (two-pass counting):

1. `int freq[26] = {0}`; for each `c` in `s`, `freq[c-'a']++`.
2. For `i = 0..n-1`: if `freq[s[i]-'a'] == 1`, return `i`.
3. Return `-1`.

## Dry Run

`s = "loveleetcode"`, counts: l:2, o:2, v:1, e:4, t:1, c:1, d:1

| i | s[i] | freq | unique? |
|---|---|---|---|
| 0 | l | 2 | no |
| 1 | o | 2 | no |
| 2 | v | 1 | **yes, return 2** |

## Complexity

- **Time:** O(n), two linear passes.
- **Space:** O(1), 26 counters (O(k) for alphabet size k).

## Edge Cases

- Single character returns `0`.
- All characters repeat (`"aabb"`) returns `-1`.
- Unique character at the very end (`"aabbc"`) returns `4`.
- Uppercase/other characters: widen the table to 256.

## Tips & Tricks

- "First ... unique / non-repeating" means **count, then scan the original string in order**.
- Common mistake: looping over the 26-entry table in step 2 returns the alphabetically first
  unique letter, not the positionally first one.
- For very long strings, an alternative is storing the first index per letter and taking the min
  among letters with count 1 (second pass is only 26 steps).
- Return an index vs a character: read the question carefully.

## Interview Follow-ups

- **Streaming version:** first non-repeating character after each new character arrives (queue +
  counts, pop from the front while the front repeats).
- First repeating character (the first index whose count is > 1, or first seen twice).
- First unique number in an array, or in a stream with a design API (LeetCode 1429).
