---
title: "Sort 0s, 1s, 2s (Dutch National Flag)"
number: 19
slug: 019-sort-0s-1s-2s
level: Intermediate
visualizer: dutch-national-flag
related: dsa/06-sorting/problems/05-sort-colors
difficulty: Medium
patterns: [dutch-national-flag, two-pointers, partition]
link: https://leetcode.com/problems/sort-colors/
---

> 📖 Full deep-dive with more approaches: [Sort Colors](../../../dsa/06-sorting/problems/05-sort-colors/)

## Problem

Given an array containing only `0`, `1` and `2`, sort it **in place** in a single pass with O(1)
extra space, without using a library sort.

- Input: `nums`
- Output: the same array, sorted

## Example

```text
Input:  nums = [2, 0, 2, 1, 1, 0]
Output: [0, 0, 1, 1, 2, 2]
```

## Approach

Brute force: counting sort. Count the 0s, 1s and 2s, then overwrite the array. That is O(n) but takes two passes.

Intuition (**Dutch National Flag**): keep three regions with three pointers:
`[0, low)` holds 0s, `[low, mid)` holds 1s, `[mid, high]` is unknown, and `(high, n)` holds 2s.
Look at `nums[mid]` and put it in its region. The unknown region shrinks by one every step.

1. `low = mid = 0`, `high = n - 1`.
2. While `mid <= high`:
   - `0`: swap `nums[low]` and `nums[mid]`, then `low++` and `mid++`.
   - `1`: `mid++`.
   - `2`: swap `nums[mid]` and `nums[high]`, then `high--`. Do **not** move `mid`, because the swapped-in value is still unknown.

## Dry Run

`nums = [2, 0, 2, 1, 1, 0]`

| low | mid | high | nums[mid] | action | array after |
|---|---|---|---|---|---|
| 0 | 0 | 5 | 2 | swap mid/high, high-- | [0,0,2,1,1,2] |
| 0 | 0 | 4 | 0 | swap low/mid, low++, mid++ | [0,0,2,1,1,2] |
| 1 | 1 | 4 | 0 | swap low/mid, low++, mid++ | [0,0,2,1,1,2] |
| 2 | 2 | 4 | 2 | swap mid/high, high-- | [0,0,1,1,2,2] |
| 2 | 2 | 3 | 1 | mid++ | [0,0,1,1,2,2] |
| 2 | 3 | 3 | 1 | mid++, stop | **[0,0,1,1,2,2]** |

## Complexity

- Time: **O(n)**, one pass, since each step shrinks the unknown region.
- Space: **O(1)**, three pointers.

## Edge Cases

- All the same value.
- Already sorted, or sorted in reverse.
- `n == 1`.
- Only two of the three values present.

## Tips & Tricks

- Signal: "sort an array with 3 distinct keys in one pass" or "3-way partition" means Dutch National Flag.
- Memory hook: "0 goes left and both pointers move; 2 goes right and only `high` moves."
- The same 3-way partition powers quicksort with many duplicate keys.
- Common mistake: doing `mid++` after swapping with `high`, which skips an unchecked element.

## Interview Follow-ups

- Sort an array of 0s and 1s (two pointers).
- 3-way partition around a pivot value (`< p`, `== p`, `> p`).
- Sort `k` colors (counting sort, or recursive partitioning in O(n log k)).
