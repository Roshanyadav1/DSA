---
title: "Check the rotation of another string"
number: 50
slug: 050-check-the-rotation-of-another-string
level: Basic
difficulty: Easy
patterns: [string-concatenation, pattern-matching]
link: https://leetcode.com/problems/rotate-string/
---

## Problem

Given two strings `s` and `goal`, return `true` if `goal` can be obtained by **rotating** `s`, that is,
by repeatedly moving the first character of `s` to the end.

- **Input:** strings `s`, `goal` (`1 ≤ |s|, |goal| ≤ 100`).
- **Output:** `true` / `false`.

## Example

```text
Input:  s = "abcde", goal = "cdeab"
Output: true     (abcde -> bcdea -> cdeab)

Input:  s = "abcde", goal = "abced"
Output: false
```

## Approach

**Intuition:** write `s` twice: `s + s = "abcdeabcde"`. Every rotation of `s` is a length-`n` window of
this doubled string (`"cdeab"` starts at index 2). So `goal` is a rotation **iff** the lengths match
and `goal` is a substring of `s + s`.

Brute force: try all `n` rotations and compare each with `goal`, O(n²).

1. If `|s| != |goal|`, return `false`.
2. Build `doubled = s + s`.
3. Return whether `doubled.find(goal) != npos`.

For guaranteed O(n), replace `find` with KMP (#60).

## Dry Run

`s = "abcde"`, `goal = "cdeab"`, `doubled = "abcdeabcde"`

| start | window | equals goal? |
|---|---|---|
| 0 | abcde | no |
| 1 | bcdea | no |
| 2 | cdeab | **yes, return true** |

## Complexity

- **Time:** O(n) with KMP; `std::string::find` is O(n²) worst case but fast in practice.
- **Space:** O(n) for the doubled string.

## Edge Cases

- Different lengths: always `false`. For `s = "aa"`, `goal = "a"`, `"a"` is inside `"aaaa"`, so
  skipping the length check would wrongly return `true`.
- Identical strings: `true` (rotation by 0).
- All same characters (`"aaa"`, `"aaa"`): `true`.
- Empty strings (if allowed): `true`.

## Tips & Tricks

- "Is B a rotation / cyclic shift of A?" means **search B inside A + A**.
- The length check is mandatory; it's the most common bug.
- The same doubling trick handles circular arrays (e.g. next greater element II).
- Mention KMP for a strict O(n) bound if the interviewer asks about worst case.

## Interview Follow-ups

- Find the **number of positions** to rotate (the index returned by `find`).
- Lexicographically smallest rotation (Booth's algorithm, or check all windows of `s + s`).
- Check rotation with O(1) extra space (compare with modular indexing for each shift).
- Rotation of arrays instead of strings (same idea using KMP on integers).
