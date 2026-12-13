---
title: "Find subarray with given sum"
number: 16
slug: 016-find-subarray-with-given-sum
level: Intermediate
difficulty: Medium
patterns: [sliding-window, two-pointers, prefix-sum]
link: https://www.geeksforgeeks.org/problems/subarray-with-given-sum-1587115621/1
---

## Problem

Given an array `arr` of **non-negative** integers and a target `s`, find a contiguous subarray whose
sum is exactly `s`. Return its `[start, end]` indices (0-based) for the first such subarray found
from the left, or `[-1]` if there is none.

- Input: `arr`, `s`
- Output: `[start, end]` or `[-1]`

## Example

```text
Input:  arr = [1, 2, 3, 7, 5], s = 12
Output: [1, 3]      (2 + 3 + 7 = 12)

Input:  arr = [1, 2, 3, 4], s = 0
Output: [-1]
```

## Approach

Brute force: fix every start `i`, extend `j` with a running sum, and stop when it hits `s`. That is O(n²).

Intuition: with **non-negative** numbers, growing the window can only increase the sum and shrinking
it can only decrease it. So a variable-size window works. Expand on the right. While the sum is too
big, shrink from the left. Each index enters and leaves the window at most once.

1. `l = 0`, `sum = 0`.
2. For each `r`: add `arr[r]` to `sum`.
3. While `sum > s` and `l <= r`: subtract `arr[l]` and do `l++`.
4. If `sum == s` and `l <= r`, return `[l, r]`.
5. After the loop, return `[-1]`.

If the array can contain **negative** numbers, the window idea breaks. Use prefix sums with a hash
map instead: when `prefix - s` has been seen before, a matching subarray ends here (O(n) time, O(n) space).

## Dry Run

`arr = [1, 2, 3, 7, 5]`, `s = 12`

| r | arr[r] | sum after add | shrink? | l | sum | match? |
|---|---|---|---|---|---|---|
| 0 | 1 | 1 | no | 0 | 1 | no |
| 1 | 2 | 3 | no | 0 | 3 | no |
| 2 | 3 | 6 | no | 0 | 6 | no |
| 3 | 7 | 13 | remove 1 | 1 | 12 | **yes, [1, 3]** |

## Complexity

- Time: **O(n)**, since `l` and `r` each move at most `n` times.
- Space: **O(1)**.

## Edge Cases

- No subarray matches: return `[-1]`.
- `s == 0`: only a zero element (or run of zeros) matches. The `l <= r` check stops an empty window from counting.
- A single element equal to `s`.
- Negative numbers: switch to the prefix-sum + hash map version.
- Large sums: use `long long`.

## Tips & Tricks

- Signal: "contiguous subarray" + "sum" + **non-negative** values means a variable sliding window.
- Signal: "subarray sum equals k" with negatives allowed means prefix sum + hash map.
- Memory hook: "too big → shrink left; too small → grow right."
- Common mistake: accepting an empty window (`l > r`) as a match when `s == 0`.

## Interview Follow-ups

- Count all subarrays with sum `k` (LeetCode 560, prefix sum + map).
- Longest subarray with sum `k`.
- Smallest subarray with sum greater than `x` (problem #33).
- Subarray sum divisible by `k` (problem #26).
