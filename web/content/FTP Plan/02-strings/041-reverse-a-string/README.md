---
title: "Reverse a string"
number: 41
slug: 041-reverse-a-string
level: Basic
difficulty: Easy
patterns: [two-pointers, in-place]
link: https://leetcode.com/problems/reverse-string/
---

## Problem

Given a string `s`, reverse it **in place** so that the first character becomes the last, the second
becomes the second-to-last, and so on.

- **Input:** a string `s` (`0 ≤ |s| ≤ 10⁵`, printable ASCII).
- **Output:** the same string with its characters in reverse order. Use O(1) extra memory.

## Example

```text
Input:  s = "hello"
Output: "olleh"

Input:  s = "Hannah"
Output: "hannaH"
```

## Approach

**Intuition:** reversing is just a mirror: position `i` swaps with position `n-1-i`. If you swap the
outermost pair and walk inward, every character lands in its mirrored slot after `n/2` swaps, and you
never need a second buffer.

Brute force: build a new string by reading `s` from the back, O(n) time and O(n) extra space.

Optimal (two pointers):

1. Set `l = 0`, `r = n - 1`.
2. While `l < r`: swap `s[l]` and `s[r]`, then `l++`, `r--`.
3. When the pointers meet or cross, the string is reversed.

## Dry Run

`s = "hello"` (n = 5)

| Step | l | r | swap | s after |
|---|---|---|---|---|
| 1 | 0 | 4 | h ↔ o | `oellh` |
| 2 | 1 | 3 | e ↔ l | `olleh` |
| 3 | 2 | 2 | stop (l == r) | `olleh` |

## Complexity

- **Time:** O(n), since each of the `n/2` swaps is O(1).
- **Space:** O(1), as we only use two index variables.

## Edge Cases

- Empty string: `r = -1`, the loop never runs.
- Single character: `l == r` immediately, nothing to do.
- Even length: pointers cross (`l > r`) instead of meeting; the `l < r` check handles both.
- Spaces and punctuation are ordinary characters and get reversed too.

## Tips & Tricks

- "Reverse ... in place" or "O(1) extra space" points to **two pointers from both ends**.
- In C++, `reverse(s.begin(), s.end())` does exactly this; know it, but be ready to write the loop.
- Common bug: looping `l <= r` with an extra swap is harmless, but looping `i < n` (full length) swaps
  everything twice and gives back the original string.
- Use `int r = (int)s.size() - 1`: `s.size() - 1` on an empty string underflows `size_t`.

## Interview Follow-ups

- Reverse the **words** in a sentence (reverse whole string, then reverse each word).
- Reverse only the vowels, or only the letters (skip non-letters with the pointers).
- Reverse a string recursively, and discuss the O(n) call-stack cost.
- Reverse each `k`-length block (LeetCode 541, Reverse String II).
