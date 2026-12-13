---
title: Remove Duplicates from Sorted Array
slug: remove-duplicates-sorted-array
difficulty: Easy
order: 1
patterns: [two-pointers, array, in-place]
companies: [Google, Microsoft, Apple, Amazon, Meta]
leetcode: https://leetcode.com/problems/remove-duplicates-from-sorted-array/
---

## Problem

Given an integer array `nums` sorted in non-decreasing order, remove the duplicates **in place**
so each unique value appears once, keeping the original relative order. Return `k`, the number of
unique elements; the first `k` slots of `nums` must hold them. What's beyond index `k − 1` doesn't
matter. Use O(1) extra memory.

## Examples

```text
Input:  nums = [1, 1, 2]
Output: 2, nums = [1, 2, _]
```

```text
Input:  nums = [0, 0, 1, 1, 1, 2, 2, 3, 3, 4]
Output: 5, nums = [0, 1, 2, 3, 4, _, _, _, _, _]
```

```text
Input:  nums = [7]
Output: 1, nums = [7]
```

## Constraints

- `1 ≤ nums.length ≤ 3 · 10⁴`
- `-100 ≤ nums[i] ≤ 100`
- `nums` is sorted in non-decreasing order.

## Intuition

Because the array is **sorted**, duplicates are **adjacent**. A value is "new" exactly when it
differs from the **last value we kept**. Use a read pointer `r` and a write pointer `w`:

```
 nums: [0, 0, 1, 1, 1, 2, 2, 3, 3, 4]
        w
        r          0 is first -> keep, w=1
           r       0 == nums[w-1]=0 -> skip
              r    1 != 0 -> nums[1]=1, w=2
 ...
 final: [0, 1, 2, 3, 4, | 2, 2, 3, 3, 4]   k = w = 5
```

Invariant: `nums[0..w−1]` holds the unique values seen so far, in order.

## Approach 1: Brute Force

Copy unique values into a `set` or a new vector and copy back — O(n) (or O(n log n) with `set`)
time but **O(n) extra space**, violating the constraint. Repeatedly calling `erase` on duplicates is
O(1) space but O(n²) time.

## Approach 2: Optimal

1. `w = 1` (the first element is always kept).
2. For `r = 1..n−1`: if `nums[r] != nums[w − 1]` → `nums[w++] = nums[r]`.
3. Return `w`.

General "keep at most `k` copies" version: keep `nums[r]` if `w < k || nums[r] != nums[w − k]`.

## Dry Run

`nums = [0, 0, 1, 1, 1, 2, 2, 3, 3, 4]`

| r | nums[r] | nums[w−1] | new? | write | w after |
|---|---|---|---|---|---|
| — | — | — | — | nums[0]=0 kept | 1 |
| 1 | 0 | 0 | no | — | 1 |
| 2 | 1 | 0 | yes | nums[1]=1 | 2 |
| 3 | 1 | 1 | no | — | 2 |
| 4 | 1 | 1 | no | — | 2 |
| 5 | 2 | 1 | yes | nums[2]=2 | 3 |
| 6 | 2 | 2 | no | — | 3 |
| 7 | 3 | 2 | yes | nums[3]=3 | 4 |
| 8 | 3 | 3 | no | — | 4 |
| 9 | 4 | 3 | yes | nums[4]=4 | **5** |

## Complexity

- **Time:** O(n) — one pass.
- **Space:** O(1).

## Edge Cases

- Single element → 1.
- All identical → 1.
- All distinct → `n`, every element writes onto itself.

## Follow-ups & Interview Tips

- **Remove Duplicates II** (allow at most 2) → compare with `nums[w − 2]`; generalise to `k`.
- **Unsorted input** → need a hash set (O(n) space) or sort first.
- STL one-liner: `return unique(nums.begin(), nums.end()) - nums.begin();` — mention it, but
  implement the pointers yourself.
- Comparing with `nums[w − 1]` (last kept) rather than `nums[r − 1]` is what makes the
  generalised `k` version work.

## Related Problems

- [Remove Duplicates from Sorted Array II](https://leetcode.com/problems/remove-duplicates-from-sorted-array-ii/)
- [Remove Element](https://leetcode.com/problems/remove-element/)
- [Move Zeroes](../../../01-arrays/problems/02-move-zeroes/)
- [Remove duplicate elements from sorted Array (GFG)](https://www.geeksforgeeks.org/problems/remove-duplicate-elements-from-sorted-array/1)
