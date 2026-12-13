---
title: "Check if array is sorted"
number: 7
slug: 007-check-if-array-is-sorted
level: Basic
difficulty: Easy
patterns: [linear-scan, adjacent-comparison]
link: https://www.geeksforgeeks.org/problems/check-if-an-array-is-sorted0701/1
---

## Problem

Given an array `arr` of `n` integers, return `true` if it is sorted in **non-decreasing** order
(`arr[i-1] ≤ arr[i]` for every `i`), otherwise `false`.

- **Input:** an integer array `arr`.
- **Output:** a boolean.

## Example

```text
Input:  arr = [1, 2, 2, 5, 8]
Output: true

Input:  arr = [1, 3, 2, 4]
Output: false   (3 > 2 at index 1-2)
```

## Approach

**Intuition:** "sorted" is a property of **neighbours**. If every adjacent pair is in order, then by
transitivity the whole array is in order (`a ≤ b` and `b ≤ c` gives `a ≤ c`). So you never need to
compare non-adjacent elements, and a single violation is enough to answer `false`.

Brute force: compare every pair `(i, j)` with `i < j`, O(n²). Or sort a copy and compare, O(n log n).

Optimal (adjacent comparison):

1. For `i` from `1` to `n-1`: if `arr[i] < arr[i-1]`, return `false` immediately.
2. If the loop finishes, return `true`.

## Dry Run

`arr = [1, 3, 2, 4]`

| i | arr[i-1] | arr[i] | arr[i] < arr[i-1]? | result        |
|---|----------|--------|--------------------|---------------|
| 1 | 1        | 3      | no                 | continue      |
| 2 | 3        | 2      | **yes**            | return false  |

For `[1, 2, 2, 5, 8]` no pair fails, so the answer is `true`.

## Complexity

- **Time:** O(n) worst case, and it exits early on the first violation.
- **Space:** O(1).

## Edge Cases

- Empty or single-element array: sorted by definition (return `true`).
- Equal neighbours `[2, 2]`: sorted under "non-decreasing"; use `<=` in the check if the problem
  demands **strictly** increasing.
- Descending check: flip the comparison.
- Start the loop at `i = 1` (or end at `n-2` when comparing `i` with `i+1`) to stay in bounds.

## Tips & Tricks

- Any "is the whole sequence monotonic?" question reduces to checking **adjacent pairs**.
- Decide early: strict (`<`) or non-strict (`≤`)? Ask the interviewer.
- `std::is_sorted(arr.begin(), arr.end())` is the library version.
- Off-by-one: `for (i = 0; i < n; i++) arr[i+1]` reads past the end.
- Recursive version: `sorted(n) = arr[n-2] ≤ arr[n-1] && sorted(n-1)`.

## Interview Follow-ups

- Check if the array is sorted **and rotated** (count drops: at most one, including the wrap-around).
- Check if it is monotonic (either all non-decreasing or all non-increasing).
- Can it be made sorted by changing at most one element?
- Find the shortest unsorted subarray that, if sorted, sorts the whole array.
