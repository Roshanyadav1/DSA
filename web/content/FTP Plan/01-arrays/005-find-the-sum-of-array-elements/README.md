---
title: "Find the sum of array elements"
number: 5
slug: 005-find-the-sum-of-array-elements
level: Basic
difficulty: Easy
patterns: [linear-scan]
link: https://www.geeksforgeeks.org/problems/sum-of-array2326/1
---

## Problem

Given an array `arr` of `n` integers, return the sum of all its elements.

- **Input:** an integer array `arr`.
- **Output:** one integer, `arr[0] + arr[1] + … + arr[n-1]`.

## Example

```text
Input:  arr = [3, 1, 4, 1, 5]
Output: 14

Input:  arr = [1000000000, 1000000000, 1000000000]
Output: 3000000000   (does not fit in a 32-bit int)
```

## Approach

**Intuition:** addition is associative, so you can fold the array into one number left to right:
keep a running total and add each element to it. The only real trap is the **type** of the total.
Three values of `1e9` already overflow a 32-bit `int`, so accumulate in `long long`.

There is no better brute force: every element affects the answer, so you must read all of them.

Steps:

1. `long long sum = 0`.
2. For each `x` in `arr`: `sum += x`.
3. Return `sum`.

## Dry Run

`arr = [3, 1, 4, 1, 5]`

| i | arr[i] | sum after |
|---|--------|-----------|
| - | -      | 0         |
| 0 | 3      | 3         |
| 1 | 1      | 4         |
| 2 | 4      | 8         |
| 3 | 1      | 9         |
| 4 | 5      | 14        |

## Complexity

- **Time:** O(n), one addition per element.
- **Space:** O(1), one accumulator.

## Edge Cases

- Empty array: the sum is `0` (the starting value).
- Large values: use `long long`, or the result silently wraps around.
- Negative numbers: no special handling; they just subtract.
- `accumulate(arr.begin(), arr.end(), 0)` returns an `int` because the init is `0`; write `0LL`.

## Tips & Tricks

- The running sum is the seed of **prefix sums** (#36): store each partial sum and any range sum
  becomes O(1).
- Always ask "can this overflow?" when you multiply or add many values.
- `std::accumulate` lives in `<numeric>`; the type of the init value is the type of the result.
- Recursive sum (`arr[n-1] + sum(n-1)`) is a common recursion warm-up, but it uses O(n) stack.

## Interview Follow-ups

- Find the average (#6) or the missing number via `n(n+1)/2 - sum` (#10).
- Sum of a range `[l, r]` for many queries (prefix sums, #36).
- Sum of all subarray sums (each `arr[i]` appears in `(i+1)·(n-i)` subarrays).
- Sum when values are given as strings / are too large for 64 bits (big-integer addition).
