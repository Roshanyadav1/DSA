---
title: "Count occurrences using binary search"
number: 133
slug: 133-count-occurrences-using-binary-search
level: Core
difficulty: Easy
patterns: [binary-search, lower-bound]
link: https://www.geeksforgeeks.org/problems/number-of-occurrence2259/1
---

## Problem

Given a sorted array `arr` (duplicates allowed) and a value `x`, return how many times `x`
appears. The algorithm must run in **O(log n)**.

- Input: sorted `vector<int> arr`, `int x`
- Output: the count (0 if `x` is absent)

## Example

```text
Input:  arr = [1,1,2,2,2,2,3], x = 2
Output: 4

Input:  arr = [1,1,2,2,2,2,3], x = 4
Output: 0
```

## Approach

In a sorted array all copies of `x` sit in one contiguous block. If you know where the block
starts and where it ends, the count is simply `end - start`. Both boundaries can be found with
binary search.
Brute force: scan and count, O(n).

1. `lower(x)`: the first index with `arr[i] >= x`.
2. `upper(x)`: the first index with `arr[i] > x`.
3. Answer is `upper(x) - lower(x)`. If `x` is absent, both return the same index, so the count is 0.
4. Both use the half-open template: `lo = 0, hi = n`, `while (lo < hi)`, and `hi = mid` when the condition holds.

## Dry Run

`arr = [1,1,2,2,2,2,3]`, `x = 2`

| search | lo | hi | mid | arr[mid] | action |
|--------|----|----|-----|----------|--------|
| lower | 0 | 7 | 3 | 2 | 2 >= 2, so hi = 3 |
| lower | 0 | 3 | 1 | 1 | 1 < 2, so lo = 2 |
| lower | 2 | 3 | 2 | 2 | hi = 2, giving lower = **2** |
| upper | 0 | 7 | 3 | 2 | 2 <= 2, so lo = 4 |
| upper | 4 | 7 | 5 | 2 | lo = 6 |
| upper | 6 | 7 | 6 | 3 | 3 > 2, so hi = 6, giving upper = **6** |

Count = 6 - 2 = **4**.

## Complexity

- **Time:** O(log n). Two binary searches.
- **Space:** O(1).

## Edge Cases

- `x` absent: lower == upper, so the count is 0 (no special case needed).
- `x` smaller than all elements, or larger than all elements.
- The whole array equals `x`: the count is n.
- Empty array: both return 0.

## Tips & Tricks

- "Count in sorted array" means `upper_bound - lower_bound`. In STL: `equal_range(x)`.
- The half-open `[lo, hi)` template never needs a separate `ans` variable: `lo` *is* the answer.
- `lower` uses `arr[mid] < x` to go right; `upper` uses `arr[mid] <= x`. That single character is the only difference.
- Mistake: finding one match and then counting linearly, which degrades to O(n).

## Interview Follow-ups

- Count the elements in a value range `[a, b]`: `upper(b) - lower(a)`.
- Check whether `x` is a *majority* element (count > n/2) in O(log n).
- Count the 1s in a sorted binary array.
- Count occurrences in a rotated sorted array.
