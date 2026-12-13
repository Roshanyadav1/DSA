---
title: "Check a palindrome string"
number: 42
slug: 042-check-a-palindrome-string
level: Basic
visualizer: valid-palindrome
related: dsa/02-strings/problems/01-valid-palindrome
difficulty: Easy
patterns: [two-pointers, string]
link: https://leetcode.com/problems/valid-palindrome/
---

> 📖 Full deep-dive with more approaches: [Valid Palindrome](../../../dsa/02-strings/problems/01-valid-palindrome/)

## Problem

Given a string `s`, return `true` if it reads the same forwards and backwards after lowercasing every
letter and ignoring all non-alphanumeric characters, otherwise `false`.

- **Input:** a string `s` (printable ASCII).
- **Output:** `true` / `false`.

## Example

```text
Input:  s = "A man, a plan, a canal: Panama"
Output: true    ("amanaplanacanalpanama")

Input:  s = "race a car"
Output: false   ("raceacar" reversed is "racaecar")
```

## Approach

**Intuition:** a palindrome mirrors around its center, so compare the first valid character with the
last, then move both inward. Instead of building a cleaned copy, each pointer just skips characters
that don't count.

Brute force: build the cleaned lowercase string and compare it with its reverse, O(n) time, O(n) space.

1. `l = 0`, `r = n - 1`.
2. While `l < r`: skip non-alphanumerics on the left, then on the right (keep `l < r` in both skips).
3. If `tolower(s[l]) != tolower(s[r])`, return `false`; else `l++`, `r--`.
4. Return `true`.

## Dry Run

`s = "race a car"` (r a c e ␣ a ␣ c a r)

| Step | l | s[l] | r | s[r] | result |
|---|---|---|---|---|---|
| 1 | 0 | r | 9 | r | equal |
| 2 | 1 | a | 8 | a | equal |
| 3 | 2 | c | 7 | c | equal |
| 4 | 3 | e | 6→5 (skip ␣) | a | **false** |

## Complexity

- **Time:** O(n), because each pointer moves at most `n` steps in total, skips included.
- **Space:** O(1), with no cleaned copy.

## Edge Cases

- Only punctuation/spaces (`" "`, `".,"`) gives `true` (the empty string is a palindrome).
- Digits count: `"0P"` gives `false`.
- Mixed case `"Aa"` gives `true` after `tolower`.
- Cast to `unsigned char` before `isalnum`/`tolower` to avoid UB on non-ASCII bytes.

## Tips & Tricks

- "Reads the same both ways" means two pointers moving inward.
- Always guard the inner skip loops with `l < r`, or a string of only symbols runs off the end.
- If the problem says "exact string" (no cleaning), it's a plain `s == reversed(s)` check.
- Remember the order: skip, compare, then move.

## Interview Follow-ups

- **Valid Palindrome II:** allow deleting at most one character (on mismatch try skipping `l` or `r`).
- Check if any permutation can form a palindrome (at most one odd character count).
- Longest palindromic substring (#51) and palindrome partitioning (#68).
