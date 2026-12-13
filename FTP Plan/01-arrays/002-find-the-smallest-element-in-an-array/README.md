---
title: "Find the smallest element in an array"
number: 2
slug: 002-find-the-smallest-element-in-an-array
level: Basic
visualizer: find-max-min
difficulty: Easy
patterns: [linear-scan]
link: https://www.geeksforgeeks.org/problems/find-minimum-and-maximum-element-in-an-array4428/1
---

## Problem

Given an array `arr` of `n` integers (`n ≥ 1`), return the **smallest** value in it.

- **Input:** an integer array `arr`.
- **Output:** a single integer, the minimum element.

## Example

```text
Input:  arr = [12, 4, 19, 1, 8]
Output: 1

Input:  arr = [7, 7, 7]
Output: 7
```

## Approach

**Intuition:** this is the mirror of #1. Keep the smallest value seen so far; any element smaller than
it becomes the new candidate. Since every element is inspected, the final candidate is the global
minimum.

Brute force: sort and take `arr[0]`, O(n log n).

Optimal (single pass):

1. Set `mn = arr[0]` (or `INT_MAX`, never `0`, since all values could be positive).
2. For each `i` from `1` to `n-1`: if `arr[i] < mn`, set `mn = arr[i]`.
3. Return `mn`.

## Dry Run

`arr = [12, 4, 19, 1, 8]`

| i | arr[i] | arr[i] < mn? | mn after |
|---|--------|--------------|----------|
| - | -      | start        | 12       |
| 1 | 4      | yes          | 4        |
| 2 | 19     | no           | 4        |
| 3 | 1      | yes          | 1        |
| 4 | 8      | no           | 1        |

Answer: `1`.

## Complexity

- **Time:** O(n), one comparison per element.
- **Space:** O(1), a single variable.

## Edge Cases

- Single element: the answer is that element.
- All positive values: initialising `mn = 0` would wrongly return `0`.
- All equal values: returns that value.
- Mix of negatives and positives: works with no special handling.
- Empty array: undefined; guard for it in real code.

## Tips & Tricks

- Same template as #1 with `<` instead of `>`; learn them as one pattern: the **running best**.
- Initialise with `arr[0]` or `INT_MAX`; `0` is the classic bug.
- `*min_element(...)` and `minmax_element(...)` exist in `<algorithm>`.
- If you need max and min together, do them in the same loop.

## Interview Follow-ups

- Find min and max together with about `3n/2` comparisons (process elements in pairs).
- Find the minimum in a **rotated sorted** array in O(log n) (binary search).
- Find the smallest **missing** positive number (different problem, much harder).
- Return the index of the first occurrence of the minimum.
