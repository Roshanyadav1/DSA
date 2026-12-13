---
title: "Median of two sorted arrays"
number: 136
slug: 136-median-of-two-sorted-arrays
level: Core
difficulty: Hard
patterns: [binary-search, partition]
link: https://leetcode.com/problems/median-of-two-sorted-arrays/
---

## Problem

Given two sorted arrays `a` (size m) and `b` (size n), return the median of the combined
sorted data as a `double`. The target complexity is **O(log(min(m, n)))**.

- Input: two sorted `vector<int>`s (either may be empty, but not both)
- Output: the median (the average of the two middle values when m + n is even)

## Example

```text
Input:  a = [1,3], b = [2]
Output: 2.0          (merged: [1,2,3])

Input:  a = [1,2], b = [3,4]
Output: 2.5          (merged: [1,2,3,4], (2+3)/2)
```

## Approach

The median splits the merged data into a **left half** and a **right half** where every left
element ≤ every right element. If you take `i` elements from `a` for the left half, you must take
`j = (m + n + 1)/2 - i` from `b`. So you only need to binary search on `i` over the smaller array.
Brute force: merge the arrays, O(m + n) time and space. A two-pointer walk to the middle is O(m + n) time and O(1) space.

1. Make sure `a` is the smaller array (swap if not). Search `i` in `[0, m]`.
2. `j = (m + n + 1)/2 - i`. Let `aL = a[i-1]`, `aR = a[i]`, `bL = b[j-1]`, `bR = b[j]`
   (use −∞ / +∞ when the index is out of range).
3. If `aL <= bR` and `bL <= aR`, the partition is correct:
   odd total gives `max(aL, bL)`; even total gives `(max(aL, bL) + min(aR, bR)) / 2`.
4. If `aL > bR`, you took too many from `a`: `hi = i - 1`. Otherwise `lo = i + 1`.

## Dry Run

`a = [1,2]`, `b = [3,4]`, m = n = 2, half = (4+1)/2 = 2

| lo | hi | i | j | aL | aR | bL | bR | check |
|----|----|---|---|----|----|----|----|-------|
| 0 | 2 | 1 | 1 | 1 | 2 | 3 | 4 | bL 3 > aR 2, so lo = 2 |
| 2 | 2 | 2 | 0 | 2 | +∞ | −∞ | 3 | valid: (max(2,−∞) + min(+∞,3)) / 2 = **2.5** |

## Complexity

- **Time:** O(log(min(m, n))). Binary search over the smaller array's cut position.
- **Space:** O(1).

## Edge Cases

- One array empty: the search runs over `i ∈ [0, 0]` and everything comes from the other array.
- All of `a` is smaller than all of `b` (or the reverse).
- Odd vs even total length.
- Duplicates across the arrays, e.g. `[1,1]` and `[1,1]`.

## Tips & Tricks

- Think "partition, not merge": the median is defined by a cut, not by the merged array.
- Always binary search on the **shorter** array. Otherwise `j` can go negative.
- `(m + n + 1) / 2` puts the extra element in the left half, so the odd case is just `max(aL, bL)`.
- Use `INT_MIN` / `INT_MAX` sentinels for empty sides. Divide by `2.0`, not `2`.

## Interview Follow-ups

- K-th smallest element of two sorted arrays (same idea, `k` instead of half).
- Median of a row-wise sorted matrix (binary search on value + counting).
- Median from a data stream (LeetCode 295, two heaps).
- Median of k sorted arrays.
