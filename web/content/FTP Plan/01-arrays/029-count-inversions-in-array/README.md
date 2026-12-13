---
title: "Count inversions in array"
number: 29
slug: 029-count-inversions-in-array
level: Advanced
difficulty: Hard
patterns: [merge-sort, divide-and-conquer]
link: https://www.geeksforgeeks.org/problems/inversion-of-array-1587115620/1
---

## Problem

An **inversion** is a pair of indices `(i, j)` with `i < j` and `a[i] > a[j]`. Given an integer
array, count its inversions. The count measures how far the array is from sorted.

- Input: `vector<int> a`
- Output: number of inversions (can be up to `n(n−1)/2`, so use `long long`)

## Example

```text
Input:  a = [2, 4, 1, 3, 5]
Output: 3          (2,1), (4,1), (4,3)

Input:  a = [5, 4, 3, 2, 1]
Output: 10
```

## Approach

**Intuition.** Split the array in halves. Inversions are either inside the left half, inside the
right half, or **cross** pairs (one in each). Recursion handles the first two. For cross pairs,
if both halves are already **sorted**, then during the merge whenever `right[j] < left[i]`, every
remaining element of the left half (`left[i..]`) is also greater than `right[j]`. So we add
`mid − i + 1` in one step instead of checking each pair.

Brute force: check all pairs with two loops, O(n²).

1. `sortCount(l, r)`: if `l ≥ r` return 0.
2. `mid = (l + r) / 2`; `cnt = sortCount(l, mid) + sortCount(mid+1, r)`.
3. Merge `a[l..mid]` and `a[mid+1..r]`: if `a[i] <= a[j]`, take `a[i]`; else take `a[j]` and
   `cnt += mid − i + 1`.
4. Copy the merged run back; return `cnt`.

## Dry Run

`a = [2, 4, 1, 3, 5]`

| Merge step | left | right | cross inversions | running total |
|------------|------|-------|------------------|---------------|
| [2] + [4] | [2] | [4] | 0 | 0 |
| [2,4] + [1] | [2,4] | [1] | 1 < 2 → +2 | 2 |
| [3] + [5] | [3] | [5] | 0 | 2 |
| [1,2,4] + [3,5] | [1,2,4] | [3,5] | 3 < 4 → +1 | 3 |

## Complexity

- **Time:** O(n log n). Merge sort recurrence `T(n) = 2T(n/2) + O(n)`.
- **Space:** O(n) for the temporary merge buffer (plus O(log n) recursion).

## Edge Cases

- Sorted array → 0; reverse-sorted → `n(n−1)/2`.
- Equal elements are **not** inversions: use `<=` when taking from the left.
- Empty or single element → 0.
- Large `n`: answer overflows `int`, use `long long`.

## Tips & Tricks

- Recognize it: "count pairs `i < j` with `a[i] > a[j]`" (or any order-based pair count) →
  **merge sort with counting** (or a Fenwick tree).
- Remember: "when right wins, everyone left in the left half is an inversion".
- Inversion count = minimum number of **adjacent** swaps to sort (bubble sort swaps).
- Common mistake: using `<` instead of `<=` counts equal pairs as inversions.
- Note: this sorts the input; pass a copy if the original is needed.

## Interview Follow-ups

- Solve with a Fenwick tree / BIT after coordinate compression.
- Reverse Pairs (LeetCode 493): count `a[i] > 2·a[j]` (count before merging).
- Count of Smaller Numbers After Self (LeetCode 315): per-element counts.
- Global and Local Inversions (LeetCode 775).
