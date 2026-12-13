---
title: "Find the second largest element"
number: 8
slug: 008-find-the-second-largest-element
level: Basic
visualizer: find-max-min
difficulty: Easy
patterns: [linear-scan]
link: https://www.geeksforgeeks.org/problems/second-largest3735/1
---

## Problem

Given an array `arr` of `n` integers, return the **second largest distinct** value. If it doesn't
exist (fewer than two distinct values), return `-1`.

- **Input:** an integer array `arr`.
- **Output:** the second largest distinct element, or `-1`.

## Example

```text
Input:  arr = [12, 35, 1, 10, 34, 1]
Output: 34

Input:  arr = [10, 10, 10]
Output: -1
```

## Approach

**Intuition:** keep the top two values seen so far, `first > second`. A new value `x` can do one of
three things:
- beat `first`: the old `first` is pushed down to `second`, and `x` becomes `first`;
- sit strictly between them: it replaces `second`;
- be equal to `first` or below `second`: it changes nothing (the equality check is what makes the
  answer **distinct**).

Brute force: sort descending and walk to the first value different from `arr[0]`, O(n log n). Or two
passes: find the max, then the max of everything `!= max`, O(n) with two scans.

Optimal (one pass):

1. `first = second = LLONG_MIN` (a sentinel smaller than any `int`).
2. For each `x`:
   - if `x > first`: `second = first`, `first = x`;
   - else if `x > second && x != first`: `second = x`.
3. Return `second == LLONG_MIN ? -1 : second`.

## Dry Run

`arr = [12, 35, 1, 10, 34, 1]`

| x  | case                 | first | second |
|----|----------------------|-------|--------|
| 12 | x > first            | 12    | -∞     |
| 35 | x > first            | 35    | 12     |
| 1  | nothing              | 35    | 12     |
| 10 | nothing              | 35    | 12     |
| 34 | between              | 35    | 34     |
| 1  | nothing              | 35    | 34     |

Answer: `34`.

## Complexity

- **Time:** O(n), a single pass with constant work per element.
- **Space:** O(1), two variables.

## Edge Cases

- All equal or one element: no second distinct value, return `-1`.
- Max appears twice `[5, 5, 3]`: answer is `3`, not `5` (the `x != first` check).
- Negative values: the sentinel must be below every `int`; `-1` or `0` as a sentinel is a bug.
- If the problem allows `-1` as a real value, return a `bool`/`optional` instead.

## Tips & Tricks

- "Second best" means track **two** running values and handle the push-down when the best changes.
- Order of the `if`s matters: check `> first` before `> second`.
- Ask whether "second largest" means **distinct**; it changes the duplicate handling.
- Generalises to "k-th largest" with a min-heap of size `k` (#34).
- Common mistake: forgetting `second = first` when updating `first`.

## Interview Follow-ups

- Second smallest (mirror the comparisons).
- Third largest distinct (track three values; LeetCode 414).
- Find both with the minimum number of comparisons (tournament method: `n + log n - 2`).
- k-th largest in general (heap / quickselect, #34).
