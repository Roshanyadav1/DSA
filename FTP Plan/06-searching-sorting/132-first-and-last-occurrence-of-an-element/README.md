---
title: "First and last occurrence of an element"
number: 132
slug: 132-first-and-last-occurrence-of-an-element
level: Core
related: dsa/07-binary-search/problems/02-first-last-position
difficulty: Medium
patterns: [binary-search, lower-bound]
link: https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/
---

> 📖 Full deep-dive with more approaches: [Find First and Last Position of Element in Sorted Array](../../../dsa/07-binary-search/problems/02-first-last-position/)

## Problem

Given an array `nums` sorted in non-decreasing order (duplicates allowed) and a `target`,
return `[first, last]`: the first and last indices where `target` appears, or `[-1, -1]` if it
does not appear. The algorithm must be **O(log n)**.

## Example

```text
Input:  nums = [5,7,7,8,8,10], target = 8
Output: [3,4]

Input:  nums = [5,7,7,8,8,10], target = 6
Output: [-1,-1]
```

## Approach

A plain binary search stops at *some* match. To find the boundary, **don't stop on a match**:
record it and keep searching toward the side you care about.
Brute force: a linear scan, O(n). Finding one match and then expanding outward is O(n) when everything equals the target.

1. `findBound(isFirst)`: standard `[lo, hi]` loop with `ans = -1`.
2. If `nums[mid] == target`: set `ans = mid`, then go left (`hi = mid - 1`) for the first
   occurrence, or right (`lo = mid + 1`) for the last.
3. Otherwise move the usual way (`<` goes right, `>` goes left).
4. Return `[findBound(true), findBound(false)]`.

## Dry Run

`nums = [5,7,7,8,8,10]`, `target = 8`, searching for the **first** occurrence:

| lo | hi | mid | nums[mid] | ans | action |
|----|----|-----|-----------|-----|--------|
| 0 | 5 | 2 | 7 | -1 | 7 < 8, so lo = 3 |
| 3 | 5 | 4 | 8 | 4 | match, go left: hi = 3 |
| 3 | 3 | 3 | 8 | 3 | match, go left: hi = 2 (stop) |

The **last** occurrence search ends with `ans = 4`.

## Complexity

- **Time:** O(log n). Two binary searches.
- **Space:** O(1).

## Edge Cases

- Target absent: both searches return `-1`.
- Every element equals the target: `[0, n-1]`.
- Empty array, or a single element.
- Target at the very start or the very end.

## Tips & Tricks

- Keywords: "first/last", "leftmost/rightmost", "count of": think boundary binary search.
- In STL terms: `first = lower_bound(target)` and `last = upper_bound(target) - 1`.
- The trick is to *record and continue* rather than *return* on a match.
- Common mistake: expanding linearly from a found index, which is O(n) in the worst case.

## Interview Follow-ups

- Count the occurrences: `last - first + 1` (#133).
- Search insert position (LeetCode 35).
- Find the first element `>= x` in a rotated array.
- Return the index range for all values in `[a, b]`.
