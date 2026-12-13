---
title: "QuickSort implementation"
number: 141
slug: 141-quicksort-implementation
level: Core
visualizer: quick-sort
related: dsa/06-sorting/problems/04-quick-sort
difficulty: Medium
patterns: [sorting, divide-and-conquer, partition]
link: https://www.geeksforgeeks.org/problems/quick-sort/1
---

> 📖 Full deep-dive with more approaches: [Quick Sort](../../../dsa/06-sorting/problems/04-quick-sort/)

## Problem

Sort an integer array in ascending order **in place** using quicksort: pick a pivot, partition
the array so smaller elements come before it and larger ones after it, then recursively sort
the two sides.

- Input: `vector<int>& arr`
- Output: the same array, sorted

## Example

```text
Input:  arr = [10,80,30,90,40,50,70]
Output: [10,30,40,50,70,80,90]

Input:  arr = [2,2,2,1]
Output: [1,2,2,2]
```

## Approach

After one partition the pivot sits at its **final sorted position**: everything left of it is
smaller and everything right of it is larger or equal. The two sides are independent subproblems,
so you recurse on each. Choosing a **random** pivot makes the O(n²) worst case (e.g. already
sorted input with a last-element pivot) extremely unlikely.
Brute force: selection or bubble sort, O(n²).

1. `partition(lo, hi)` (Lomuto): swap a random element to `hi` and use it as the pivot.
   Keep `i` = the end of the "< pivot" zone. For each `j` in `[lo, hi)`, if `a[j] < pivot`, swap `a[i]` and `a[j]`, then `i++`.
2. Swap the pivot into `a[i]` and return `i`.
3. `quickSort(lo, hi)`: if `lo < hi`, set `p = partition(lo, hi)`, then sort `[lo, p-1]` and `[p+1, hi]`.

## Dry Run

The first partition of `[10,80,30,90,40,50,70]`. For the trace the pivot is the last element (70).

| j | a[j] | a[j] < 70? | i after | array |
|---|------|------------|---------|-------|
| 0 | 10 | yes | 1 | [10,80,30,90,40,50,70] |
| 1 | 80 | no | 1 | unchanged |
| 2 | 30 | yes | 2 | [10,30,80,90,40,50,70] |
| 3 | 90 | no | 2 | unchanged |
| 4 | 40 | yes | 3 | [10,30,40,90,80,50,70] |
| 5 | 50 | yes | 4 | [10,30,40,50,80,90,70] |
| end | | swap a[4] and pivot | p = 4 | [10,30,40,50,**70**,90,80] |

Then recurse on `[10,30,40,50]` and `[90,80]`.

## Complexity

- **Time:** O(n log n) average (balanced splits give log n levels of O(n) work), O(n²) worst case.
- **Space:** O(log n) average recursion depth (O(n) worst case; recursing on the smaller side first bounds it to O(log n)).

## Edge Cases

- Empty array or a single element: nothing to do.
- Already sorted / reverse sorted: a fixed last pivot becomes O(n²), so randomize.
- Many duplicates (`[2,2,2,2]`): Lomuto degrades. Use 3-way (Dutch flag) partitioning.
- Quicksort is **not stable**.

## Tips & Tricks

- Remember: "partition puts one element in its final place, then recurse on both sides".
- The Lomuto invariant: `a[lo..i-1] < pivot`, `a[i..j-1] >= pivot`.
- Hoare partition does fewer swaps but is trickier: it returns a split point, not the pivot's index.
- Common bugs: recursing on `[lo, p]` (infinite loop) and forgetting the final pivot swap.

## Interview Follow-ups

- Quickselect for the k-th smallest element (#146), the same partition with only one recursive call.
- 3-way partition for many duplicates (Sort Colors, LeetCode 75).
- Iterative quicksort with an explicit stack.
- Why does `std::sort` use introsort? It switches to heapsort when recursion gets too deep.
