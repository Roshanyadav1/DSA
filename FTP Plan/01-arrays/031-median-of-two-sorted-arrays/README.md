---
title: "Median of two sorted arrays"
number: 31
slug: 031-median-of-two-sorted-arrays
level: Advanced
difficulty: Hard
patterns: [binary-search, partition]
link: https://leetcode.com/problems/median-of-two-sorted-arrays/
---

## Problem

Given two sorted arrays `A` (size `m`) and `B` (size `n`), return the **median** of the combined
`m + n` elements as a `double`. The target is **O(log(min(m, n)))** time, so you may not merge.

- Input: two sorted integer arrays (at least one is non-empty).
- Output: the median (average of the two middle values when `m + n` is even).

## Example

```text
Input:  A = [1, 3], B = [2]
Output: 2.0          (merged = 1 2 3)

Input:  A = [1, 2], B = [3, 4]
Output: 2.5          (merged = 1 2 3 4 -> (2 + 3) / 2)
```

## Approach

**Brute force:** merge both arrays with two pointers and pick the middle, O(m + n) time.

**Intuition:** the median splits the merged array into a left half and a right half of equal size
(left gets the extra element when the total is odd). If we take `i` elements from `A` for the left
half, we must take `j = half − i` from `B`. The split is correct exactly when every left element is
`<=` every right element, i.e. `A[i−1] <= B[j]` and `B[j−1] <= A[i]`. As `i` grows, `A[i−1]` grows
and `B[j]` shrinks, so the right `i` can be **binary searched**.

1. Make `A` the shorter array (search over `i ∈ [0, m]`). `half = (m + n + 1) / 2`.
2. While `lo <= hi`: `i = (lo + hi) / 2`, `j = half − i`.
3. Read the four border values, using `−∞` / `+∞` when an index falls off an end:
   `Al = A[i−1]`, `Ar = A[i]`, `Bl = B[j−1]`, `Br = B[j]`.
4. If `Al > Br`, too many from `A`: `hi = i − 1`. If `Bl > Ar`, too few: `lo = i + 1`.
5. Otherwise the split is valid: odd total → `max(Al, Bl)`; even → `(max(Al, Bl) + min(Ar, Br)) / 2`.

## Dry Run

`A = [1, 2]`, `B = [3, 4]`, `m = n = 2`, `half = 2`.

| lo | hi | i | j | Al | Ar | Bl | Br | Decision |
|----|----|---|---|----|----|----|----|----------|
| 0 | 2 | 1 | 1 | 1 | 2 | 3 | 4 | Bl 3 > Ar 2 → lo = 2 |
| 2 | 2 | 2 | 0 | 2 | +∞ | −∞ | 3 | valid → (max(2,−∞) + min(+∞,3)) / 2 = **2.5** |

## Complexity

- **Time:** O(log(min(m, n))), since we binary search only over the shorter array.
- **Space:** O(1), just a few indices and border values.

## Edge Cases

- One array empty: the search runs with `m = 0`, `i = 0`, and the answer comes from `B` alone.
- All of `A` smaller than all of `B` (or vice versa): the split lands at `i = m` or `i = 0`.
- Duplicates across arrays: the `<=` comparisons handle ties.
- Even vs odd total length: `half = (m+n+1)/2` puts the extra element on the left.
- Large values: use `INT_MIN` / `INT_MAX` sentinels (or `long long`) and divide by `2.0`.

## Tips & Tricks

- "Two sorted arrays" + "log time" means **binary search on the partition**, not on values.
- Always search the **shorter** array; otherwise `j` can go negative or past `n`.
- Remember the two cross-checks: `Al <= Br` and `Bl <= Ar` (same-array pairs are sorted already).
- Common mistake: integer division for the even case; divide by `2.0`.
- Draw the four border cells around the cut; the code follows directly from that picture.

## Interview Follow-ups

- Find the **k-th smallest** element of two sorted arrays (same partition idea with `half = k`).
- Median of **k sorted arrays** (binary search on value, or a heap).
- Running median of a **stream** (two heaps).
- Explain why the O(m + n) merge is acceptable when the arrays are tiny.
