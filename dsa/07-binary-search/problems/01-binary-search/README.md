---
title: Binary Search
slug: binary-search
difficulty: Easy
order: 1
patterns: [binary-search, array]
companies: [Amazon, Microsoft, Google, Apple]
leetcode: https://leetcode.com/problems/binary-search/
visualizer: binary-search
---

## Problem

Given a sorted (ascending) array of **distinct** integers `nums` and an integer `target`, return
the index of `target` if it exists, otherwise return `-1`. Your algorithm must run in **O(log n)**.

## Examples

```text
Input:  nums = [-1,0,3,5,9,12], target = 9
Output: 4
Explanation: 9 is at index 4.
```

```text
Input:  nums = [-1,0,3,5,9,12], target = 2
Output: -1
Explanation: 2 is not in the array.
```

```text
Input:  nums = [5], target = 5
Output: 0
```

## Constraints

- `1 <= nums.length <= 10^4`
- `-10^4 < nums[i], target < 10^4`
- All values are unique and sorted ascending.

## Intuition

"Sorted" + "O(log n)" is the loudest binary-search signal there is. Compare `target` with the middle
element: if the middle is smaller, everything to its left is smaller too → discard the left half.
If larger, discard the right half. Each comparison removes half of the remaining candidates.

```text
[-1, 0, 3, 5, 9, 12]     target 9
  lo    mid        hi    3 < 9 → go right
           lo mid  hi    9 == 9 → found
```

## Approach 1: Brute Force

Linear scan: check every element.

- Time: **O(n)** — violates the O(log n) requirement.
- Space: **O(1)**.

## Approach 2: Optimal

Iterative binary search on the closed interval `[lo, hi]`:

1. `lo = 0`, `hi = n − 1`.
2. While `lo <= hi` (interval non-empty):
   1. `mid = lo + (hi − lo) / 2`.
   2. If `nums[mid] == target` → return `mid`.
   3. If `nums[mid] < target` → `lo = mid + 1` (answer is right of mid).
   4. Else → `hi = mid − 1` (answer is left of mid).
3. Return `-1` (interval became empty).

**Invariant:** if `target` is in the array, its index is always inside `[lo, hi]`.

## Dry Run

`nums = [-1,0,3,5,9,12], target = 9`

| step | lo | hi | mid | nums[mid] | comparison | action |
|---|---|---|---|---|---|---|
| 1 | 0 | 5 | 2 | 3 | 3 < 9 | lo = 3 |
| 2 | 3 | 5 | 4 | 9 | 9 == 9 | return **4** |

`target = 2`: (lo,hi,mid) = (0,5,2) → 3>2 → hi=1; (0,1,0) → -1<2 → lo=1; (1,1,1) → 0<2 → lo=2;
now lo > hi → return **-1**.

## Complexity

- **Time: O(log n)** — the interval halves each iteration.
- **Space: O(1)** — iterative, just three integers.

## Edge Cases

- Single element (equal or not equal).
- Target smaller than `nums[0]` or larger than `nums[n−1]` → loop ends quickly with -1.
- Target at index 0 or n−1 — verify your bounds include them.
- Very large arrays → `lo + hi` overflow (use the safe mid formula).

## Follow-ups & Interview Tips

- *Recursive version?* Same logic; mention O(log n) stack space.
- *With duplicates, return the first occurrence?* Switch to lower-bound (next problem).
- *Insert position if missing?* Return `lo` at the end — it's where the target would go
  ([Search Insert Position](https://leetcode.com/problems/search-insert-position/)).
- Interviewers watch for `<=` vs `<` and `mid ± 1` consistency — state your invariant.

## Related Problems

- [Search Insert Position](https://leetcode.com/problems/search-insert-position/)
- [Find First and Last Position of Element in Sorted Array](../02-first-last-position/)
- [Search in Rotated Sorted Array](../03-search-rotated-sorted-array/)
- [Guess Number Higher or Lower](https://leetcode.com/problems/guess-number-higher-or-lower/)
