---
title: "Minimum Difference Pair"
number: 235
slug: 235-minimum-difference-pair
level: Greedy & Scheduling
difficulty: Easy
patterns: [sorting, adjacent-scan]
link: https://leetcode.com/problems/minimum-absolute-difference/
---

## Problem

Given an array of **distinct** integers `arr`, find the **minimum absolute difference** between any two elements, and return **all pairs** `[a, b]` (with `a < b`) that achieve it, in ascending order.

Output: the minimum difference and the list of pairs.

## Example

```text
Input:  arr = [2, 4, 5, 9, 7]
Output: minDiff = 1, pairs = [[4,5]]
```

```text
Input:  arr = [4, 2, 1, 3]
Output: minDiff = 1, pairs = [[1,2],[2,3],[3,4]]
```

## Approach

**Intuition:** After sorting, the closest partner of any element is one of its **neighbours**. If `a < b < c`, then `c − a = (c − b) + (b − a)`, which is at least either of the adjacent gaps. So only the `n − 1` adjacent gaps need checking, not all `n²` pairs.

Brute force: compare every pair, at O(n²).

1. Sort `arr`.
2. Scan adjacent pairs and compute `best = min(arr[i+1] − arr[i])`.
3. Scan again (or in the same pass, resetting the list when a smaller gap appears) and collect every pair whose gap equals `best`.
4. Return `best` and the pairs. They are already in ascending order because the array is sorted.

## Dry Run

`arr = [2,4,5,9,7]`, sorted to `[2,4,5,7,9]`.

| i | pair | gap | best | pairs |
|---|------|-----|------|-------|
| 0 | (2,4) | 2 | 2 | [[2,4]] |
| 1 | (4,5) | 1 | 1 | [[4,5]] (reset) |
| 2 | (5,7) | 2 | 1 | [[4,5]] |
| 3 | (7,9) | 2 | 1 | [[4,5]] |

## Complexity

- **Time:** O(n log n), dominated by the sort. The scan is O(n).
- **Space:** O(1) extra besides the sort and the output list.

## Edge Cases

- Only two elements: their difference is the answer.
- Negative numbers: sorting handles them, and the gaps stay non-negative.
- Large values (±10⁹): compute gaps as `long long` to avoid overflow in `b − a`.
- Duplicates (if allowed): the min diff is 0, from adjacent equal elements.

## Tips & Tricks

- "Closest pair", "min gap" or "smallest difference" in 1-D: **sort, then compare neighbours**.
- One pass with a reset: when `gap < best`, clear the list. When `gap == best`, append.
- When two arrays are involved (min difference between `A[i]` and `B[j]`), sort both and use two pointers.
- Common mistake: comparing all pairs after sorting. That is unnecessary O(n²).

## Interview Follow-ups

- Min difference between elements of **two** arrays (sort both and use two pointers, or the smallest range).
- Minimise `max − min` after picking `k` elements (LeetCode 1984: sort and use a window of size k).
- Elements arrive in a stream: keep a balanced BST (`set`) and check the predecessor and successor on insert.
- Closest pair of points in 2-D (divide and conquer, O(n log n)).
