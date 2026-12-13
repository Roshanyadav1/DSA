---
title: Move Zeroes
slug: move-zeroes
difficulty: Easy
order: 2
patterns: [array, two-pointers, in-place]
companies: [Meta, Bloomberg, Amazon, Apple]
leetcode: https://leetcode.com/problems/move-zeroes/
visualizer: move-zeroes
---

## Problem

Given an integer array `nums`, move all `0`s to the end while keeping the **relative order** of the
non-zero elements. Do it **in place** without copying the array.

## Examples

```text
Input:  nums = [0, 1, 0, 3, 12]
Output: [1, 3, 12, 0, 0]
```

```text
Input:  nums = [0]
Output: [0]
```

```text
Input:  nums = [4, 2, 0, 0, 1]
Output: [4, 2, 1, 0, 0]
```

## Constraints

- `1 ≤ nums.length ≤ 10⁴`
- `-2³¹ ≤ nums[i] ≤ 2³¹ - 1`

## Intuition

"In place" + "keep relative order" → the **write pointer** (a.k.a. slow/fast pointers) pattern.

- A **read** pointer `r` scans every element.
- A **write** pointer `w` marks where the next non-zero should go.

Every time `r` finds a non-zero, swap it into position `w` and advance `w`. Zeros naturally
bubble to the right.

```
 w,r
  v
 [0, 1, 0, 3, 12]   r=0: zero, skip
  w  r
 [1, 0, 0, 3, 12]   r=1: non-zero -> swap(w,r), w=1
     w     r
 [1, 3, 0, 0, 12]   r=3: non-zero -> swap, w=2
        w       r
 [1, 3, 12, 0, 0]   r=4: non-zero -> swap, w=3
```

Invariant: `nums[0..w-1]` are the non-zeros seen so far (in order); `nums[w..r-1]` are all zeros.

## Approach 1: Brute Force

Copy non-zeros into a new array, pad with zeros, copy back. O(n) time but **O(n) extra space**,
which violates "in place". Or bubble each zero to the end — O(n²).

## Approach 2: Optimal

1. `w = 0`.
2. For `r = 0..n-1`: if `nums[r] != 0`, `swap(nums[w], nums[r])`, `w++`.
3. Done — positions `w..n-1` now hold zeros.

(Variant: copy non-zeros forward with `nums[w++] = nums[r]`, then fill `nums[w..]` with 0. Same
complexity; the swap version does fewer writes when there are few zeros.)

## Dry Run

`nums = [0, 1, 0, 3, 12]`

| r | nums[r] | action | w after | array after |
|---|---|---|---|---|
| 0 | 0 | skip | 0 | [0, 1, 0, 3, 12] |
| 1 | 1 | swap(0, 1) | 1 | [1, 0, 0, 3, 12] |
| 2 | 0 | skip | 1 | [1, 0, 0, 3, 12] |
| 3 | 3 | swap(1, 3) | 2 | [1, 3, 0, 0, 12] |
| 4 | 12 | swap(2, 4) | 3 | **[1, 3, 12, 0, 0]** |

## Complexity

- **Time:** O(n) — single pass.
- **Space:** O(1) — two indices.

## Edge Cases

- No zeros → every element swaps with itself (`w == r`); array unchanged.
- All zeros → `w` stays 0; nothing moves.
- Single element.

## Follow-ups & Interview Tips

- Minimise writes: only swap when `w != r`.
- The same template solves **Remove Element**, **Remove Duplicates from Sorted Array** and
  partitioning (move evens before odds). Recognise it by "in place, keep order".
- If order did **not** matter, you could swap zeros with the last element — even fewer moves.

## Related Problems

- [Remove Element](https://leetcode.com/problems/remove-element/)
- [Remove Duplicates from Sorted Array](../../../04-two-pointers/problems/01-remove-duplicates-sorted-array/)
- [Sort Array By Parity](https://leetcode.com/problems/sort-array-by-parity/)
- [Move all zeroes to end of array (GFG)](https://www.geeksforgeeks.org/problems/move-all-zeroes-to-end-of-array0751/1)
