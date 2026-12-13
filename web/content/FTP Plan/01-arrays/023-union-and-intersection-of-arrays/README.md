---
title: "Union and Intersection of arrays"
number: 23
slug: 023-union-and-intersection-of-arrays
level: Intermediate
difficulty: Easy
patterns: [two-pointers, hashing]
link: https://www.geeksforgeeks.org/problems/union-of-two-sorted-arrays-1587115621/1
---

## Problem

Given two **sorted** integer arrays `a` and `b` (they may contain duplicates), return:

- the **union**: every distinct value that appears in either array, in sorted order;
- the **intersection**: every distinct value that appears in both arrays, in sorted order.

- Input: `vector<int> a`, `vector<int> b` (both sorted ascending)
- Output: two sorted vectors of distinct values

## Example

```text
Input:  a = [1, 1, 2, 3, 4, 5], b = [2, 3, 3, 5, 6]
Output: union        = [1, 2, 3, 4, 5, 6]
        intersection = [2, 3, 5]
```

## Approach

**Intuition.** Because both arrays are sorted, the smaller of the two current heads can be decided
immediately: if `a[i] < b[j]`, then `a[i]` can't appear later in `b`, so it goes only to the
union. Equal heads go to both. This is the merge step of merge sort with a "skip duplicates" check.

Brute force: insert everything into a `set` (union) and check membership (intersection),
O((n+m) log(n+m)) and extra space. That is the right tool when the arrays are **unsorted**.

1. `i = j = 0`. Helper `push(v, x)` appends `x` only if `v` is empty or `v.back() != x`.
2. While both have elements:
   - `a[i] < b[j]` → `push(uni, a[i++])`.
   - `a[i] > b[j]` → `push(uni, b[j++])`.
   - equal → `push(uni, a[i])`, `push(inter, a[i])`, advance both.
3. Push the leftovers of whichever array remains into the union.

## Dry Run

`a = [1,1,2,3,4,5]`, `b = [2,3,3,5,6]`

| i | j | a[i] | b[j] | action | union | inter |
|---|---|------|------|--------|-------|-------|
| 0 | 0 | 1 | 2 | a smaller | [1] | [] |
| 1 | 0 | 1 | 2 | a smaller (dup skip) | [1] | [] |
| 2 | 0 | 2 | 2 | equal | [1,2] | [2] |
| 3 | 1 | 3 | 3 | equal | [1,2,3] | [2,3] |
| 4 | 2 | 4 | 3 | b smaller (dup skip) | [1,2,3] | [2,3] |
| 4 | 3 | 4 | 5 | a smaller | [1,2,3,4] | [2,3] |
| 5 | 3 | 5 | 5 | equal | [1,2,3,4,5] | [2,3,5] |
| 6 | 4 | - | 6 | leftover b | [1,2,3,4,5,6] | [2,3,5] |

## Complexity

- **Time:** O(n + m). Each pointer only moves forward.
- **Space:** O(1) extra besides the output arrays.

## Edge Cases

- One array empty: union = distinct values of the other, intersection empty.
- No common elements: intersection empty.
- Identical arrays: union = intersection = distinct values.
- Heavy duplicates like `[2,2,2]` and `[2,2]` → union `[2]`, intersection `[2]`.

## Tips & Tricks

- Recognize it: "two sorted arrays" + "combine/compare" → two-pointer merge.
- Dedup by comparing with `result.back()` instead of keeping a set.
- Unsorted input? Use `unordered_set` (O(n + m) average) or sort first.
- Common mistake: forgetting to dedup the **leftover** tail of the longer array.

## Interview Follow-ups

- Intersection keeping multiplicity (LeetCode 350, count map or two pointers).
- One array is huge and the other tiny: binary search each small element in the big one, O(m log n).
- Arrays too large for memory: stream both through the same two-pointer merge.
- Intersection of `k` sorted arrays.
