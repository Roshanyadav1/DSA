---
title: "Maximum index difference"
number: 30
slug: 030-maximum-index-difference
level: Advanced
difficulty: Medium
patterns: [prefix-min, suffix-max, two-pointers]
link: https://www.geeksforgeeks.org/problems/maximum-index-1587115620/1
---

## Problem

Given an integer array `a`, find the maximum value of `j − i` such that `i ≤ j` and
`a[i] ≤ a[j]`. (LeetCode calls this the "Maximum Width Ramp".)

- Input: `vector<int> a`
- Output: the maximum `j − i` (0 if no pair with `i < j` works, since `i = j` always does)

## Example

```text
Input:  a = [34, 8, 10, 3, 2, 80, 30, 33, 1]
Output: 6          (i = 1, j = 7: 8 <= 33)

Input:  a = [9, 2, 1]
Output: 0
```

## Approach

**Intuition.** A good left end `i` should be as **small** as possible in value, so only prefix
minimums matter: `LMin[i] = min(a[0..i])`. A good right end should be as **large** as possible,
so only suffix maximums matter: `RMax[j] = max(a[j..n−1])`. Both arrays are non-increasing. Now
walk two pointers: if `LMin[i] ≤ RMax[j]`, some valid pair spans `i..j`, so record `j − i` and try
a farther `j`. Otherwise the left value is too big, so move `i` forward to a smaller minimum.

Brute force: check every pair `(i, j)`, O(n²).

1. Build `LMin` left-to-right and `RMax` right-to-left.
2. `i = j = 0`, `best = 0`.
3. While `i < n` and `j < n`: if `LMin[i] ≤ RMax[j]`, `best = max(best, j − i)`, `j++`; else `i++`.

## Dry Run

`a = [34, 8, 10, 3, 2, 80, 30, 33, 1]`
`LMin = [34, 8, 8, 3, 2, 2, 2, 2, 1]`, `RMax = [80, 80, 80, 80, 80, 80, 33, 33, 1]`

| i | j | LMin[i] | RMax[j] | action | best |
|---|---|---------|---------|--------|------|
| 0 | 0..5 | 34 | 80 | j++ each step | 5 |
| 0 | 6 | 34 | 33 | i++ | 5 |
| 1 | 6 | 8 | 33 | best = 5, j++ | 5 |
| 1 | 7 | 8 | 33 | best = 6, j++ | 6 |
| 1..7 | 8 | ≥2 | 1 | i++ | 6 |
| 8 | 8 | 1 | 1 | best = max(6, 0) | 6 |

## Complexity

- **Time:** O(n). Building the two arrays is O(n), and each pointer moves at most `n` times.
- **Space:** O(n) for `LMin` and `RMax`.

## Edge Cases

- Strictly decreasing array → 0.
- Non-decreasing array → `n − 1`.
- All equal → `n − 1` (condition is `≤`).
- Single element → 0.

## Tips & Tricks

- Recognize it: "maximize `j − i` subject to `a[i] ≤ a[j]`" → prefix min + suffix max + two pointers.
- Remember: "small on the left, big on the right": only those candidates can be optimal.
- A monotonic decreasing stack of candidate `i`s gives an O(n) alternative (LeetCode 962).
- Common mistake: sorting values breaks the index relationship unless you sort `(value, index)`
  pairs and track the running minimum index (an O(n log n) alternative).

## Interview Follow-ups

- Strict version `a[i] < a[j]`.
- Maximum `j − i` with `a[j] − a[i] ≥ k`.
- Return the actual pair `(i, j)`.
- Maximum `a[j] − a[i]` with `i < j` is a different problem (Stock Buy/Sell, #40).
