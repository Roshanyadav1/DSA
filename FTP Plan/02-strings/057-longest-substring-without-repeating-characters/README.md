---
title: "Longest substring without repeating characters"
number: 57
slug: 057-longest-substring-without-repeating-characters
level: Intermediate
visualizer: longest-substring-no-repeat
related: dsa/05-sliding-window/problems/02-longest-substring-without-repeating
difficulty: Medium
patterns: [sliding-window, hashing]
link: https://leetcode.com/problems/longest-substring-without-repeating-characters/
---

> 📖 Full deep-dive with more approaches: [Longest Substring Without Repeating Characters](../../../dsa/05-sliding-window/problems/02-longest-substring-without-repeating/)

## Problem

Given a string `s`, return the length of the longest **contiguous** substring in which no character
repeats.

- **Input:** a string `s` (`0 ≤ |s| ≤ 5·10⁴`, ASCII).
- **Output:** the maximum length.

## Example

```text
Input:  s = "abcabcbb"
Output: 3      ("abc")

Input:  s = "pwwkew"
Output: 3      ("wke"; "pwke" is a subsequence, not a substring)
```

## Approach

**Intuition:** keep a window `[left, right]` with all-distinct characters. When `s[right]` already
appears **inside** the window, the window can't contain both copies, so `left` jumps right past the
previous copy. Storing each character's last index makes that jump O(1).

Brute force: check every substring for duplicates, O(n³) (O(n²) with a set per start).

1. `lastSeen[256] = -1`, `left = 0`, `best = 0`.
2. For each `right`: if `lastSeen[c] >= left`, set `left = lastSeen[c] + 1`.
3. `lastSeen[c] = right`; `best = max(best, right - left + 1)`.

## Dry Run

`s = "abba"`

| right | c | lastSeen[c] | left | window | best |
|---|---|---|---|---|---|
| 0 | a | -1 | 0 | a | 1 |
| 1 | b | -1 | 0 | ab | 2 |
| 2 | b | 1 ≥ 0 | 2 | b | 2 |
| 3 | a | 0 < 2 (outside) | 2 | ba | 2 |

## Complexity

- **Time:** O(n), one pass with O(1) work per character.
- **Space:** O(1), a fixed 256-entry table.

## Edge Cases

- Empty string: `0`.
- All the same (`"bbbb"`): `1`.
- All distinct: `n`.
- `"abba"`: the stale `'a'` at index 0 is outside the window; the `>= left` check prevents moving `left` backwards.

## Tips & Tricks

- "Longest substring with all distinct / no repeats" means a **variable sliding window**.
- The `lastSeen[c] >= left` guard (or `left = max(left, ...)`) is the classic bug spot.
- Use `unsigned char` as the index for safety.
- The set-based version (shrink while duplicate) is easier to explain first, then optimize to the jump.

## Interview Follow-ups

- Longest substring with at most `k` distinct characters (count map + shrink).
- Return the substring itself (record `left` when `best` updates).
- Longest repeating character replacement (#52), the "at most k changes" cousin.
- Count substrings with all distinct characters (add `right - left + 1` each step).
