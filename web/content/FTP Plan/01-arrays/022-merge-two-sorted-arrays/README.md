---
title: "Merge two sorted arrays"
number: 22
slug: 022-merge-two-sorted-arrays
level: Intermediate
difficulty: Easy
patterns: [two-pointers, merge]
link: https://leetcode.com/problems/merge-sorted-array/
---

## Problem

You are given two arrays sorted in non-decreasing order: `nums1` of length `m + n` whose first `m`
slots hold real values (the last `n` are `0` placeholders), and `nums2` of length `n`. Merge
`nums2` into `nums1` **in place** so that `nums1` becomes one sorted array of length `m + n`.

- Input: `nums1`, `m`, `nums2`, `n`
- Output: nothing returned; `nums1` is modified

## Example

```text
Input:  nums1 = [1, 2, 3, 0, 0, 0], m = 3, nums2 = [2, 5, 6], n = 3
Output: nums1 = [1, 2, 2, 3, 5, 6]

Input:  nums1 = [0], m = 0, nums2 = [1], n = 1
Output: nums1 = [1]
```

## Approach

**Intuition.** Merging from the front would overwrite values of `nums1` we still need. The free
space is at the **back**, so fill from the back: the largest remaining element of either array
belongs in the last empty slot. The write pointer can never overtake the `nums1` read pointer,
because there are always exactly `j + 1` unread `nums2` values filling the gap.

Brute force: copy `nums2` into the tail and `sort`, O((m+n) log(m+n)).

1. `i = m − 1` (end of real `nums1`), `j = n − 1` (end of `nums2`), `k = m + n − 1` (write slot).
2. While `j ≥ 0`: if `i ≥ 0` and `nums1[i] > nums2[j]`, write `nums1[i--]`; else write `nums2[j--]`.
   Store it at `nums1[k--]`.
3. When `j < 0`, the remaining `nums1[0..i]` is already in place, so stop.

## Dry Run

`nums1 = [1,2,3,0,0,0]`, `nums2 = [2,5,6]`

| i | j | k | compare | write | nums1 |
|---|---|---|---------|-------|-------|
| 2 | 2 | 5 | 3 vs 6 | 6 | [1,2,3,0,0,6] |
| 2 | 1 | 4 | 3 vs 5 | 5 | [1,2,3,0,5,6] |
| 2 | 0 | 3 | 3 vs 2 | 3 | [1,2,3,3,5,6] |
| 1 | 0 | 2 | 2 vs 2 | 2 (nums2) | [1,2,2,3,5,6] |
| 1 | -1 | 1 | done | | [1,2,2,3,5,6] |

## Complexity

- **Time:** O(m + n). Each element is written exactly once.
- **Space:** O(1). Merging happens in place using the buffer at the end of `nums1`.

## Edge Cases

- `m = 0`: everything comes from `nums2`.
- `n = 0`: nothing to do.
- All of `nums2` smaller than `nums1` (or larger).
- Duplicates across the arrays.

## Tips & Tricks

- Recognize it: "two sorted inputs, one output" → two-pointer merge (the merge step of merge sort).
- Remember: **fill from the back** when the buffer is at the back.
- Loop on `j ≥ 0`, not `i ≥ 0`: leftover `nums1` values are already placed.
- Common mistake: forgetting the `i ≥ 0` guard and reading `nums1[-1]`.

## Interview Follow-ups

- Merge two sorted arrays **without any extra space** where both have fixed sizes (gap method / Shell-sort idea, O((m+n) log(m+n))).
- Merge `k` sorted arrays (min-heap, O(N log k)).
- Merge two sorted linked lists.
- Find the median of two sorted arrays without fully merging (#31).
