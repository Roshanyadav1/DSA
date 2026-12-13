---
title: "Search in rotated sorted array"
number: 135
slug: 135-search-in-rotated-sorted-array
level: Core
related: dsa/07-binary-search/problems/03-search-rotated-sorted-array
difficulty: Medium
patterns: [binary-search, modified-binary-search]
link: https://leetcode.com/problems/search-in-rotated-sorted-array/
---

> 📖 Full deep-dive with more approaches: [Search in Rotated Sorted Array](../../../dsa/07-binary-search/problems/03-search-rotated-sorted-array/)

## Problem

A sorted array of **distinct** integers was rotated at an unknown pivot
(e.g. `[0,1,2,4,5,6,7]` becomes `[4,5,6,7,0,1,2]`). Given the rotated array and a `target`,
return the target's index or `-1`, in **O(log n)**.

## Example

```text
Input:  nums = [4,5,6,7,0,1,2], target = 0
Output: 4

Input:  nums = [4,5,6,7,0,1,2], target = 3
Output: -1
```

## Approach

Cut a rotated array anywhere and **at least one half is fully sorted**. Compare `nums[lo]` with
`nums[mid]` to find which half that is. For a sorted half you can check in O(1) whether the target
lies inside its range. If it does, search there; if not, search the other half.
Brute force: a linear scan, O(n).

1. `lo = 0, hi = n-1`. While `lo <= hi`, compute `mid`. If `nums[mid] == target`, return `mid`.
2. If `nums[lo] <= nums[mid]`, the **left half is sorted**:
   if `nums[lo] <= target < nums[mid]`, set `hi = mid - 1`, else `lo = mid + 1`.
3. Otherwise the **right half is sorted**:
   if `nums[mid] < target <= nums[hi]`, set `lo = mid + 1`, else `hi = mid - 1`.
4. Return `-1`.

## Dry Run

`nums = [4,5,6,7,0,1,2]`, `target = 0`

| lo | hi | mid | nums[mid] | sorted half | target inside? | action |
|----|----|-----|-----------|-------------|----------------|--------|
| 0 | 6 | 3 | 7 | left [4..7] | no | lo = 4 |
| 4 | 6 | 5 | 1 | left [0..1] | yes (0 ≤ 0 < 1) | hi = 4 |
| 4 | 4 | 4 | 0 | match | | return 4 |

## Complexity

- **Time:** O(log n). One half is discarded each step.
- **Space:** O(1).

## Edge Cases

- No rotation (already sorted): the left half is always sorted, so this is plain binary search.
- Rotation by n-1 (the minimum is at the last index).
- Two elements, e.g. `[3,1]`: the `<=` in `nums[lo] <= nums[mid]` matters when `lo == mid`.
- Target absent.

## Tips & Tricks

- Recognize it: "rotated" + "sorted" + "O(log n)".
- Mantra: *find the sorted half, then ask whether the target is in it.*
- Use `<=` in `nums[lo] <= nums[mid]`; using `<` breaks on two-element windows.
- The range checks are half-open on the `mid` side (`target < nums[mid]`), because `mid` was already checked.

## Interview Follow-ups

- Duplicates allowed (LeetCode 81): when `nums[lo] == nums[mid] == nums[hi]`, shrink both ends. Worst case becomes O(n).
- Find the minimum / rotation count (LeetCode 153).
- Find the pivot first, then run a normal binary search on the correct side (two-pass approach).
