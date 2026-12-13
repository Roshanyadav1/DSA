---
title: Find Peak Element
slug: find-peak-element
difficulty: Medium
order: 4
patterns: [binary-search, array]
companies: [Meta, Google, Microsoft, Amazon, Uber]
leetcode: https://leetcode.com/problems/find-peak-element/
---

## Problem

A **peak** is an element strictly greater than its neighbours. Given `nums` where
`nums[i] != nums[i+1]`, return the index of **any** peak. Imagine `nums[-1] = nums[n] = −∞`, so the
ends can be peaks too. Must run in **O(log n)**.

## Examples

```text
Input:  nums = [1,2,3,1]
Output: 2
Explanation: 3 is greater than 2 and 1.
```

```text
Input:  nums = [1,2,1,3,5,6,4]
Output: 5
Explanation: index 1 (value 2) and index 5 (value 6) are both peaks; returning either is accepted.
             The binary search below returns 5.
```

```text
Input:  nums = [5,4,3]
Output: 0
Explanation: nums[-1] = −∞, so 5 is a peak.
```

## Constraints

- `1 <= nums.length <= 1000`
- `-2^31 <= nums[i] <= 2^31 - 1`
- `nums[i] != nums[i + 1]` for all valid `i`.

## Intuition

The array isn't sorted, so why does binary search apply? Look at `mid` and its right neighbour:

```text
case A: nums[mid] < nums[mid+1]          case B: nums[mid] > nums[mid+1]
             /                                      \
         mid/  → climbing up                         \mid  → going down
   a peak MUST exist on the right             a peak exists at mid or on the left
   (we keep climbing; eventually the          (mid itself may be the peak)
    array ends at −∞ so we must come down)
```

If you're walking uphill, there must be a top ahead, because the array ends in −∞. That's a
monotonic "which side has a guaranteed peak" decision → binary search.

## Approach 1: Brute Force

Scan for the first `i` with `nums[i] > nums[i+1]` (or return `n−1`). The first downward step is a peak.

- Time: **O(n)**.
- Space: **O(1)**.

## Approach 2: Optimal

Binary search on the slope with the `lo < hi` template:

1. `lo = 0`, `hi = n − 1`.
2. While `lo < hi`:
   1. `mid = lo + (hi − lo) / 2` (so `mid + 1 <= hi` is always valid).
   2. If `nums[mid] < nums[mid + 1]` → peak is to the right: `lo = mid + 1`.
   3. Else → peak is at `mid` or to the left: `hi = mid`.
3. Return `lo` (when `lo == hi`, that index is a peak).

## Dry Run

`nums = [1,2,1,3,5,6,4]`

| lo | hi | mid | nums[mid] | nums[mid+1] | slope | action |
|---|---|---|---|---|---|---|
| 0 | 6 | 3 | 3 | 5 | up | lo = 4 |
| 4 | 6 | 5 | 6 | 4 | down | hi = 5 |
| 4 | 5 | 4 | 5 | 6 | up | lo = 5 |
| 5 | 5 | – | – | – | stop | return **5** |

## Complexity

- **Time: O(log n)** — range halves each iteration.
- **Space: O(1)**.

## Edge Cases

- Single element → index 0 (loop doesn't run).
- Strictly increasing → last index; strictly decreasing → index 0.
- Values at `INT_MIN`/`INT_MAX` — we only compare neighbours, never add, so no overflow.

## Follow-ups & Interview Tips

- Emphasise the guarantee `nums[i] != nums[i+1]`; with plateaus the slope argument breaks.
- *2D version:* [Find a Peak Element II](https://leetcode.com/problems/find-a-peak-element-ii/) — binary search over columns, take the max of each column.
- *Mountain array* (exactly one peak): same code finds the summit
  ([Peak Index in a Mountain Array](https://leetcode.com/problems/peak-index-in-a-mountain-array/)).

## Related Problems

- [Peak Index in a Mountain Array](https://leetcode.com/problems/peak-index-in-a-mountain-array/)
- [Find in Mountain Array](https://leetcode.com/problems/find-in-mountain-array/)
- [Find Minimum in Rotated Sorted Array](https://leetcode.com/problems/find-minimum-in-rotated-sorted-array/)
- [Search in Rotated Sorted Array](../03-search-rotated-sorted-array/)
