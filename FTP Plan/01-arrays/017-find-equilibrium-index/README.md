---
title: "Find equilibrium index"
number: 17
slug: 017-find-equilibrium-index
level: Intermediate
difficulty: Easy
patterns: [prefix-sum]
link: https://leetcode.com/problems/find-pivot-index/
---

## Problem

Given an integer array `arr`, find the **equilibrium index**: the first index `i` where the sum of
the elements strictly to its left equals the sum of the elements strictly to its right. An empty
side has sum `0`. Return `-1` if no such index exists.

- Input: `arr`
- Output: the leftmost equilibrium index, or `-1`

## Example

```text
Input:  arr = [-7, 1, 5, 2, -4, 3, 0]
Output: 3          (left: -7 + 1 + 5 = -1, right: -4 + 3 + 0 = -1)

Input:  arr = [1, 2, 3]
Output: -1
```

## Approach

Brute force: for each `i`, sum the left part and the right part separately. That is O(n²).

Intuition: once you know the `total` sum, the right sum at `i` is simply
`total - leftSum - arr[i]`. Keep `leftSum` running as you scan, so each check takes O(1).

1. `total = sum(arr)`, `leftSum = 0`.
2. For each `i`: compute `rightSum = total - leftSum - arr[i]`.
3. If `leftSum == rightSum`, return `i`.
4. Otherwise do `leftSum += arr[i]`.
5. Return `-1`.

## Dry Run

`arr = [-7, 1, 5, 2, -4, 3, 0]`, `total = 0`

| i | arr[i] | leftSum | rightSum = 0 - left - arr[i] | equal? |
|---|---|---|---|---|
| 0 | -7 | 0 | 7 | no |
| 1 | 1 | -7 | 6 | no |
| 2 | 5 | -6 | 1 | no |
| 3 | 2 | -1 | -1 | **yes, return 3** |

## Complexity

- Time: **O(n)**, two passes (total, then scan).
- Space: **O(1)**, two running sums.

## Edge Cases

- Single element: both sides are empty, so index `0` is an equilibrium.
- Index `0` or `n-1` can be the answer (the empty side counts as `0`).
- No equilibrium: return `-1`.
- Negative values are fine. Use `long long` for large sums.

## Tips & Tricks

- Signal: "left part vs right part" comparisons at every index call for **total minus prefix**.
- Memory hook: `right = total - left - self`.
- Update `leftSum` **after** the check, because the element itself belongs to neither side.
- Common mistake: building separate prefix and suffix arrays (works, but uses O(n) extra space for no reason).

## Interview Follow-ups

- Return all equilibrium indices.
- Split the array into two parts with equal sum (the element goes to one side).
- Split into three parts with equal sum.
- Minimise `|leftSum - rightSum|` instead of requiring equality.
