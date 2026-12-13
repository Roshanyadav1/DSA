---
title: "Longest Repeating Character Replacement"
number: 52
slug: 052-longest-repeating-character-replacement
level: Intermediate
difficulty: Medium
patterns: [sliding-window, frequency-count]
link: https://leetcode.com/problems/longest-repeating-character-replacement/
---

## Problem

Given an uppercase string `s` and an integer `k`, you may change **at most `k`** characters to any other
uppercase letter. Return the length of the longest substring that can be made of one repeated letter.

- **Input:** `s` (`1 ≤ |s| ≤ 10⁵`, `'A'..'Z'`), `k` (`0 ≤ k ≤ |s|`).
- **Output:** the maximum achievable length.

## Example

```text
Input:  s = "ABAB", k = 2
Output: 4        (change both A's -> "BBBB")

Input:  s = "AABABBA", k = 1
Output: 4        (change the middle A -> "AABBBBA", the window "BBBB")
```

## Approach

**Intuition:** in a window, the cheapest plan is to keep the most frequent letter and change everything
else. So a window is valid iff `windowLen - maxFreq ≤ k`. Grow the window to the right; when it becomes
invalid, slide the left edge by one. The window never shrinks, so its size always equals the best answer
found so far.

`maxFreq` is never decreased when the left edge moves. That's safe: the answer only grows when a
**larger** `maxFreq` appears, so a stale (too high) value can only keep the window at its old size,
never produce a wrong larger answer.

Brute force: try every substring and count, O(26·n²).

1. `cnt[26] = {0}`, `l = 0`, `maxFreq = 0`.
2. For `r = 0..n-1`: `cnt[s[r]]++`, `maxFreq = max(maxFreq, cnt[s[r]])`.
3. If `(r - l + 1) - maxFreq > k`: `cnt[s[l]]--`, `l++` (slide, don't shrink).
4. Answer is `n - l` at the end (or track `max(r - l + 1)`).

## Dry Run

`s = "AABABBA"`, `k = 1`

(`cnt` and the window are shown after adding `s[r]`, before any slide.)

| r | s[r] | cnt A/B | maxFreq | window | len - maxFreq | action | best |
|---|---|---|---|---|---|---|---|
| 0 | A | 1/0 | 1 | A | 0 | grow | 1 |
| 1 | A | 2/0 | 2 | AA | 0 | grow | 2 |
| 2 | B | 2/1 | 2 | AAB | 1 | grow | 3 |
| 3 | A | 3/1 | 3 | AABA | 1 | grow | 4 |
| 4 | B | 3/2 | 3 | AABAB | 2 > 1 | slide, window ABAB | 4 |
| 5 | B | 2/3 | 3 | ABABB | 2 > 1 | slide, window BABB | 4 |
| 6 | A | 2/3 | 3 | BABBA | 2 > 1 | slide, window ABBA | 4 |

## Complexity

- **Time:** O(n), each index enters the window once and `l` moves at most `n` times.
- **Space:** O(1), 26 counters.

## Edge Cases

- `k = 0`: the longest run of one letter.
- `k ≥ n`: the whole string.
- All same letters: `n`.
- Single character: `1`.

## Tips & Tricks

- "Longest substring with at most k changes/bad elements" means a **variable sliding window** with a validity condition.
- Memorize the validity test: `windowLen - maxFreq <= k`.
- Don't recompute `maxFreq` by scanning 26 counts when shrinking; the stale-max trick keeps it O(n).
- `if` (slide by one) instead of `while` (shrink) is intentional here; both give the right answer.

## Interview Follow-ups

- Max consecutive ones III (binary array, flip at most `k` zeros): the same window.
- Return the substring itself, not just its length (record `l` when the best updates).
- Lowercase + uppercase or Unicode: use a larger table or a hash map.
- Minimum `k` needed to reach a target length (binary search on `k` with this check).
