---
title: "Find the largest element in an array"
number: 1
slug: 001-find-the-largest-element-in-an-array
level: Basic
visualizer: find-max-min
difficulty: Easy
patterns: [linear-scan]
link: https://www.geeksforgeeks.org/problems/largest-element-in-array4009/1
---

## Problem

Given an array `arr` of `n` integers (`n ≥ 1`), return the **largest** value in it.

- **Input:** an integer array `arr`.
- **Output:** a single integer, the maximum element.

## Example

```text
Input:  arr = [3, 7, 2, 9, 4]
Output: 9

Input:  arr = [-5, -2, -8]
Output: -2
```

## Approach

**Intuition:** the maximum must be *some* element, and you cannot know which one without looking at
every element at least once. So keep a "best so far" and update it whenever you see something
bigger. After one pass, "best so far" is the best overall.

Brute force: sort and take the last element, O(n log n). Not needed.

Optimal (single pass):

1. Set `mx = arr[0]` (never `0`: the array could be all negative).
2. For each `i` from `1` to `n-1`: if `arr[i] > mx`, set `mx = arr[i]`.
3. Return `mx`.

## Dry Run

`arr = [3, 7, 2, 9, 4]`

| i | arr[i] | arr[i] > mx? | mx after |
|---|--------|--------------|----------|
| - | -      | start        | 3        |
| 1 | 7      | yes          | 7        |
| 2 | 2      | no           | 7        |
| 3 | 9      | yes          | 9        |
| 4 | 4      | no           | 9        |

Answer: `9`.

## Complexity

- **Time:** O(n), each element is compared exactly once.
- **Space:** O(1), only one extra variable.

## Edge Cases

- Single element: the answer is that element (the loop never runs).
- All negative values: initialising `mx = 0` would wrongly return `0`.
- Duplicated maximum (`[5, 5, 1]`): still `5`; `>` vs `>=` doesn't matter for the value.
- Values near `INT_MAX` / `INT_MIN`: no arithmetic is done, so no overflow.
- Empty array: undefined; guard for it in real code.

## Tips & Tricks

- "Find max / min / best" over an unsorted array is a one-pass **running best** problem.
- Initialise with the first element (or `INT_MIN`), never with `0`.
- In C++, `*max_element(arr.begin(), arr.end())` does the same thing; know both.
- The same loop finds max and min together; that template reappears in #2 and #8.
- If you also need the index, track `idx` alongside `mx`.

## Interview Follow-ups

- Find max and min using fewer than `2n` comparisons (compare elements in pairs: about `3n/2`).
- Find the largest element recursively, or with divide and conquer.
- Find the second largest in one pass (see #8).
- Find the k largest elements (heap, see #34).
