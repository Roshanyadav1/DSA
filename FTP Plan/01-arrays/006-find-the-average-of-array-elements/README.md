---
title: "Find the average of array elements"
number: 6
slug: 006-find-the-average-of-array-elements
level: Basic
difficulty: Easy
patterns: [linear-scan]
link: https://www.geeksforgeeks.org/problems/average-of-array/1
---

## Problem

Given a non-empty array `arr` of `n` integers, return the arithmetic mean
`(arr[0] + … + arr[n-1]) / n` as a floating-point number.

- **Input:** an integer array `arr` (`n ≥ 1`).
- **Output:** a `double`, the average.

## Example

```text
Input:  arr = [1, 2, 3, 4]
Output: 2.5

Input:  arr = [10, 20, 30]
Output: 20
```

## Approach

**Intuition:** average = sum / count. The two classic bugs are both about types: (1) the sum can
overflow `int`, and (2) `int / int` in C++ **truncates**, so `10 / 4` is `2`, not `2.5`. Sum in
`long long`, then convert to `double` **before** dividing.

Steps:

1. `long long sum = 0`; add every element (see #5).
2. Return `(double)sum / n`.

## Dry Run

`arr = [1, 2, 3, 4]`

| i | arr[i] | sum after |
|---|--------|-----------|
| 0 | 1      | 1         |
| 1 | 2      | 3         |
| 2 | 3      | 6         |
| 3 | 4      | 10        |

`(double)10 / 4 = 2.5`. Without the cast, `10 / 4 = 2`.

## Complexity

- **Time:** O(n), one pass to sum.
- **Space:** O(1).

## Edge Cases

- Empty array: division by zero; return `0` or throw, but decide explicitly.
- Non-integer result: you need the `double` cast.
- Huge values: `long long` sum; for values beyond that, use the running mean
  `mean += (x - mean) / (i + 1)` which never stores the full sum.
- Negative numbers: casting still works; note `int` division truncates toward zero, not floor.

## Tips & Tricks

- Remember the cast rule: at least one operand must be floating before `/`.
- `(double)(sum / n)` is still wrong: the integer division already happened.
- Printing: use `fixed << setprecision(2)` when a fixed number of decimals is asked.
- Averages of **windows** (size `k`) use a sliding window: add the new element, drop the old one.

## Interview Follow-ups

- Maximum average subarray of length `k` (sliding window).
- Running/streaming average without storing all values.
- Median instead of mean (sort, or two heaps for a stream).
- Average of elements that satisfy a condition (count only those you add).
