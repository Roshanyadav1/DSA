---
title: Search in Rotated Sorted Array
slug: search-rotated-sorted-array
difficulty: Medium
order: 3
patterns: [binary-search, modified-binary-search, array]
companies: [Meta, Amazon, Microsoft, LinkedIn, Google, Bloomberg]
leetcode: https://leetcode.com/problems/search-in-rotated-sorted-array/
---

## Problem

A sorted array of **distinct** integers was rotated at an unknown pivot, e.g. `[0,1,2,4,5,6,7]` →
`[4,5,6,7,0,1,2]`. Given the rotated array `nums` and a `target`, return its index or `-1`.
Required: **O(log n)**.

## Examples

```text
Input:  nums = [4,5,6,7,0,1,2], target = 0
Output: 4
```

```text
Input:  nums = [4,5,6,7,0,1,2], target = 3
Output: -1
```

```text
Input:  nums = [1], target = 0
Output: -1
```

## Constraints

- `1 <= nums.length <= 5000`
- `-10^4 <= nums[i], target <= 10^4`
- All values are unique; `nums` is a rotation of a sorted array.

## Intuition

The array is two sorted runs glued together:

```text
 value
   7 |        *
   6 |     *
   5 |  *
   4 |*
   2 |                    *
   1 |                 *
   0 |              *
     +---------------------
      0  1  2  3  4  5  6   index
      \__ run 1 __/ \run 2/
```

Pick any `mid`. The segment `[lo, mid]` or the segment `[mid, hi]` **must be fully sorted** (the
"break" can be in at most one of them). For the sorted half we know its min and max exactly, so we
can tell in O(1) whether `target` lies inside it. If yes, search there; otherwise search the other half.

How to tell which half is sorted? If `nums[lo] <= nums[mid]`, the left half has no break.

## Approach 1: Brute Force

Linear scan for the target.

- Time: **O(n)**.
- Space: **O(1)**.

(Another O(log n) approach: binary-search the rotation point first, then do a normal binary search
in the correct run — two passes, same complexity.)

## Approach 2: Optimal

One-pass modified binary search:

1. `lo = 0`, `hi = n − 1`.
2. While `lo <= hi`:
   1. `mid = lo + (hi − lo) / 2`; if `nums[mid] == target` return `mid`.
   2. If `nums[lo] <= nums[mid]` (**left half sorted**):
      - if `nums[lo] <= target < nums[mid]` → `hi = mid − 1`;
      - else → `lo = mid + 1`.
   3. Else (**right half sorted**):
      - if `nums[mid] < target <= nums[hi]` → `lo = mid + 1`;
      - else → `hi = mid − 1`.
3. Return `-1`.

## Dry Run

`nums = [4,5,6,7,0,1,2], target = 0`

| lo | hi | mid | nums[mid] | sorted half | target in it? | action |
|---|---|---|---|---|---|---|
| 0 | 6 | 3 | 7 | left [4..7] | 4 ≤ 0? no | lo = 4 |
| 4 | 6 | 5 | 1 | left [0..1] (nums[4]=0 ≤ 1) | 0 ≤ 0 < 1 yes | hi = 4 |
| 4 | 4 | 4 | 0 | – | found | return **4** |

## Complexity

- **Time: O(log n)** — every iteration discards half the range.
- **Space: O(1)**.

## Edge Cases

- No rotation (already sorted) → left half always sorted; it becomes plain binary search.
- One or two elements → `nums[lo] <= nums[mid]` uses `<=` because `lo == mid` is possible.
- Target equals `nums[lo]` or `nums[hi]` → inclusive comparisons on the sorted side.
- Rotation by n−1 (e.g., `[2,3,4,5,1]`).

## Follow-ups & Interview Tips

- *With duplicates* ([Search in Rotated Sorted Array II](https://leetcode.com/problems/search-in-rotated-sorted-array-ii/)):
  when `nums[lo] == nums[mid] == nums[hi]` you can't tell which half is sorted → shrink `lo++, hi--`;
  worst case becomes O(n).
- *Find the minimum / rotation count?* Compare `nums[mid]` with `nums[hi]`.
- Draw the two-run picture on the whiteboard — it makes the case analysis obvious.

## Related Problems

- [Find Minimum in Rotated Sorted Array](https://leetcode.com/problems/find-minimum-in-rotated-sorted-array/)
- [Search in Rotated Sorted Array II](https://leetcode.com/problems/search-in-rotated-sorted-array-ii/)
- [Binary Search](../01-binary-search/)
- [Find Peak Element](../04-find-peak-element/)
