---
title: "MergeSort implementation"
number: 142
slug: 142-mergesort-implementation
level: Core
visualizer: merge-sort
related: dsa/06-sorting/problems/03-merge-sort
difficulty: Medium
patterns: [sorting, divide-and-conquer]
link: https://leetcode.com/problems/sort-an-array/
---

> 📖 Full deep-dive with more approaches: [Merge Sort](../../../dsa/06-sorting/problems/03-merge-sort/)

## Problem

Sort an integer array in ascending order in **O(n log n)** time using merge sort: split the array
in half, sort each half recursively, then merge the two sorted halves.

- Input: `vector<int>& nums`
- Output: the same array, sorted

## Example

```text
Input:  nums = [38,27,43,3,9,82,10]
Output: [3,9,10,27,38,43,82]

Input:  nums = [5,1,1,2,0,0]
Output: [0,0,1,1,2,5]
```

## Approach

Merging two **already sorted** lists is easy and linear: repeatedly take the smaller front
element. A single element is sorted by definition, so split until size 1 and merge back up.
There are log n levels and each level merges n elements in total.
Brute force: insertion sort, O(n²).

1. `mergeSort(lo, hi)`: if `lo >= hi`, return.
2. `mid = lo + (hi - lo)/2`. Sort `[lo, mid]` and `[mid+1, hi]`.
3. Merge: pointers `i` (left half) and `j` (right half). Copy the smaller into `tmp`, using
   `<=` so equal elements keep their order (**stable**). Copy any leftovers.
4. Copy `tmp` back into `nums[lo..hi]`.

## Dry Run

`[38,27,43,3,9,82,10]`, merges bottom-up:

| level | merges | result |
|-------|--------|--------|
| 1 | [38]+[27], [43]+[3], [9]+[82] | [27,38] [3,43] [9,82] [10] |
| 2 | [27,38]+[3,43], [9,82]+[10] | [3,27,38,43] [9,10,82] |
| 3 | [3,27,38,43]+[9,10,82] | [3,9,10,27,38,43,82] |

## Complexity

- **Time:** O(n log n) in every case. log n levels, O(n) merge work per level.
- **Space:** O(n) for the merge buffer, plus O(log n) recursion stack.

## Edge Cases

- Empty array or a single element.
- Duplicates: `<=` in the merge keeps the sort stable.
- Already sorted input still costs O(n log n). Optional optimization: skip the merge if `nums[mid] <= nums[mid+1]`.
- Very large n: allocate one buffer once instead of a new vector per merge.

## Tips & Tricks

- Use merge sort when you need **guaranteed** O(n log n), **stability**, or sorting of **linked lists** (O(1) extra space there).
- The merge step is the reusable idea: counting inversions, count of smaller numbers after self, merging k sorted lists.
- Common bugs: using `<` instead of `<=` (loses stability) and forgetting to copy the leftovers.
- `std::stable_sort` is a merge sort.

## Interview Follow-ups

- Count inversions in an array (count during the merge, O(n log n)).
- Sort a linked list (LeetCode 148).
- Bottom-up iterative merge sort (no recursion).
- External sort: sorting data that doesn't fit in RAM by merging sorted chunks.
