---
title: "Binary Search"
number: 131
slug: 131-binary-search
level: Core
visualizer: binary-search
related: dsa/07-binary-search/problems/01-binary-search
difficulty: Easy
patterns: [binary-search]
link: https://leetcode.com/problems/binary-search/
---

> 📖 Full deep-dive with more approaches: [Binary Search](../../../dsa/07-binary-search/problems/01-binary-search/)

## Problem

Given an array `nums` sorted in ascending order (distinct values) and an integer `target`,
return the index of `target`, or `-1` if it is not present. The algorithm must be **O(log n)**.

- Input: sorted `vector<int> nums`, `int target`
- Output: an index or `-1`

## Example

```text
Input:  nums = [-1,0,3,5,9,12], target = 9
Output: 4

Input:  nums = [-1,0,3,5,9,12], target = 2
Output: -1
```

## Approach

Because the array is sorted, one comparison with the middle element tells you which half
*cannot* contain the target, so you discard half the search space each step.
Brute force: a linear scan, O(n).

1. Keep a closed window `[lo, hi] = [0, n-1]`.
2. While `lo <= hi`: compute `mid = lo + (hi - lo) / 2` (this form avoids overflow).
3. If `nums[mid] == target`, return `mid`.
4. If `nums[mid] < target`, the target is to the right: `lo = mid + 1`; otherwise `hi = mid - 1`.
5. The window is empty, so return `-1`.

## Dry Run

`nums = [-1,0,3,5,9,12]`, `target = 9`

| lo | hi | mid | nums[mid] | action |
|----|----|-----|-----------|--------|
| 0 | 5 | 2 | 3 | 3 < 9, so lo = 3 |
| 3 | 5 | 4 | 9 | found, return 4 |

## Complexity

- **Time:** O(log n). The window halves every iteration.
- **Space:** O(1). Only a few index variables.

## Edge Cases

- Empty array: the loop never runs, so return `-1`.
- Single element (match or no match).
- Target smaller than `nums[0]` or larger than `nums[n-1]`.
- Large indices: `(lo + hi) / 2` can overflow, so use `lo + (hi - lo) / 2`.

## Tips & Tricks

- "Sorted" plus "O(log n)" almost always means binary search.
- Pick one loop invariant and stick to it: a closed window `[lo, hi]` goes with `lo <= hi` and `hi = mid - 1`.
- Common bug: `hi = mid` with `lo <= hi` loops forever. Mixing invariant styles causes off-by-one errors.
- In C++, `lower_bound` / `binary_search` exist, but interviewers want the hand-written loop.

## Interview Follow-ups

- Return the insertion position when the target is missing (LeetCode 35, Search Insert Position).
- Duplicates allowed: find the first or last occurrence (#132).
- Array of unknown size (#149).
- Recursive version: what is its space cost? (O(log n) stack)
