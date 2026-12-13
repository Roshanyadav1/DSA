---
title: "Smallest window that contains all characters of another string"
number: 61
slug: 061-smallest-window-that-contains-all-characters-of
level: Advanced
difficulty: Hard
patterns: [sliding-window, frequency-count]
link: https://www.geeksforgeeks.org/problems/smallest-window-in-a-string-containing-all-the-characters-of-another-string-1587115621/1
---

## Problem

Given a string `s` and a pattern `p`, find the **smallest substring of `s`** that contains every
character of `p` with at least the same multiplicity. If several windows have the minimum length,
return the one with the **smallest starting index**; if none exists, return `"-1"` (GFG convention).

- **Input:** `s`, `p` (lowercase, `1 ≤ |s|, |p| ≤ 10⁵`).
- **Output:** the window, or `"-1"`.

## Example

```text
Input:  s = "timetopractice", p = "toc"
Output: "toprac"

Input:  s = "zoomlazapzo", p = "oza"
Output: "apzo"
```

## Approach

**Intuition:** this is the same problem as #55 (minimum window substring), with GFG's output rules.
A window is "good" when, for every letter, it holds at least as many copies as `p`. Grow the right edge
until the window is good, then shrink the left edge while it stays good. Each good window found while
shrinking is a candidate; keeping only **strictly** smaller ones automatically keeps the leftmost tie.

A `formed` counter (how many of `p`'s characters are currently satisfied, counting duplicates) makes
the "is it good?" check O(1).

Brute force: check all O(n²) substrings with a count comparison each, O(26 · n²).

1. `need[26]` = counts of `p`; `required = |p|`.
2. For `r = 0..n-1`: `need[s[r]]--`; if it was `> 0` before, `required--`.
3. While `required == 0`: if `r - l + 1 < bestLen`, save `(l, len)`; `need[s[l]]++`; if it becomes `> 0`, `required++`; `l++`.
4. Return the saved window or `"-1"`.

## Dry Run

`s = "zoomlazapzo"`, `p = "oza"` (only the moments when the window becomes good)

| r | s[r] | good window | after shrinking | best |
|---|---|---|---|---|
| 5 | a | zoomla | zoomla (z needed) | zoomla (6) |
| 6 | z | oomlaz | omlaz | omlaz (5) |
| 10 | o | mlazapzo | apzo | **apzo (4)** |

At `r = 10` the shrink drops `m`, `l`, the surplus `a` and the surplus `z`, then stops because
removing the last `a` would break the window.

## Complexity

- **Time:** O(|s| + |p|), with both pointers moving forward only.
- **Space:** O(1), 26 counters.

## Edge Cases

- `|p| > |s|`: `"-1"`.
- Duplicates in `p` (`"aab"`): the window needs two `a`s.
- Several minimum windows: strict `<` keeps the leftmost one.
- `p` letters missing from `s`: `"-1"`.

## Tips & Tricks

- Same template as #55: **expand, then shrink while valid, record inside the shrink loop**.
- Recognize the variant by the return rules (`"-1"`, leftmost tie); read them carefully.
- `need[c] < 0` just means surplus; only crossing back above 0 makes the window invalid.
- If the problem asks for all **distinct characters of s itself**, set `p` = the distinct letters of `s`.

## Interview Follow-ups

- Smallest window containing all distinct characters of the same string (GFG classic).
- Return the length only, or the count of minimum windows.
- Order matters (minimum window subsequence): two pointers forward then backward, or DP.
- Uppercase/mixed input: widen the table to 128 or 256.
