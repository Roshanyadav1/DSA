---
title: "Move all zeros to end"
number: 12
slug: 012-move-all-zeros-to-end
level: Intermediate
visualizer: move-zeroes
related: dsa/01-arrays/problems/02-move-zeroes
difficulty: Easy
patterns: [two-pointers, in-place]
link: https://leetcode.com/problems/move-zeroes/
---

> 📖 Full deep-dive with more approaches: [Move Zeroes](../../../dsa/01-arrays/problems/02-move-zeroes/)

## Problem

Given an integer array `nums`, move every `0` to the end while keeping the **relative order** of
the non-zero elements. Modify the array in place.

- Input: `nums`
- Output: the same array with zeros at the end

## Example

```text
Input:  nums = [0, 1, 0, 3, 12]
Output: [1, 3, 12, 0, 0]
```

## Approach

Brute force: copy the non-zeros into a new array and pad with zeros. O(n) time but O(n) extra space.

Intuition: keep a write pointer `w` that marks where the next non-zero belongs. A read pointer `r`
scans the array. Each non-zero is swapped into slot `w`. Because `r` visits elements left to right,
non-zeros keep their order, and the zeros get pushed into the gap behind `w`.

1. `w = 0`.
2. For each `r` from `0` to `n-1`: if `nums[r] != 0`, swap `nums[w]` and `nums[r]`, then `w++`.
3. Positions `w..n-1` now hold all the zeros.

## Dry Run

`nums = [0, 1, 0, 3, 12]`

| r | nums[r] | action | w after | array |
|---|---|---|---|---|
| 0 | 0 | skip | 0 | [0,1,0,3,12] |
| 1 | 1 | swap(0,1) | 1 | [1,0,0,3,12] |
| 2 | 0 | skip | 1 | [1,0,0,3,12] |
| 3 | 3 | swap(1,3) | 2 | [1,3,0,0,12] |
| 4 | 12 | swap(2,4) | 3 | **[1,3,12,0,0]** |

## Complexity

- Time: **O(n)**, a single pass.
- Space: **O(1)**, only two indices.

## Edge Cases

- No zeros: every swap is a self-swap and the array is unchanged.
- All zeros: `w` never moves.
- Single element.
- Negative numbers count as non-zero.

## Tips & Tricks

- Signal: "keep the order of some elements and push the others to one side, in place" calls for a **read/write pointer**.
- It is the same skeleton as "remove element" and "remove duplicates from a sorted array".
- The swap version does fewer writes than "copy forward, then fill zeros" when there are few zeros.
- Common mistake: swapping zeros forward from the front, which breaks the relative order.

## Interview Follow-ups

- Move zeros to the **front** instead (scan from the right).
- Minimise the total number of writes.
- Partition by any predicate, for example negatives before positives with the order kept (stable partition).
