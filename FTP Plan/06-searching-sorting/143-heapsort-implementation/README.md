---
title: "HeapSort implementation"
number: 143
slug: 143-heapsort-implementation
level: Core
difficulty: Medium
patterns: [sorting, heap]
link: https://leetcode.com/problems/sort-an-array/
---

## Problem

Sort an integer array in ascending order **in place** using heap sort: build a max-heap inside
the array, then repeatedly move the maximum to the end.

- Input: `vector<int>& arr`
- Output: the same array, sorted, with O(1) extra space

## Example

```text
Input:  arr = [4,10,3,5,1]
Output: [1,3,4,5,10]

Input:  arr = [12,11,13,5,6,7]
Output: [5,6,7,11,12,13]
```

## Approach

An array can represent a complete binary tree: the children of `i` are `2i+1` and `2i+2`.
In a **max-heap**, the root `a[0]` is the largest element. Swap it with the last element; the
maximum is now in its final place. Shrink the heap by one and **sift down** the new root to
restore the heap. Repeat n−1 times.
Brute force: selection sort, which finds the max by scanning in O(n) each time, O(n²) total. The heap finds it in O(log n).

1. **Build heap:** for `i` from `n/2 - 1` down to 0, call `heapify(n, i)`. Leaves are already heaps. This costs O(n) in total.
2. `heapify(size, i)`: find the largest of `i`, `2i+1`, `2i+2` (within `size`). If it is not `i`, swap and continue from that child.
3. **Extract:** for `end` from `n-1` down to 1, swap `a[0]` and `a[end]`, then call `heapify(end, 0)`.

## Dry Run

`arr = [4,10,3,5,1]`

| step | action | array (heap part before \|) |
|------|--------|-----------------------------|
| build i=1 | 10 ≥ children 5,1, no change | [4,10,3,5,1] |
| build i=0 | 4 < 10, swap; then 4 < 5, swap | [10,5,3,4,1] |
| end=4 | swap 10 to the end, sift 1 down | [5,4,3,1 \| 10] |
| end=3 | swap 5 to the end, sift 1 down | [4,1,3 \| 5,10] |
| end=2 | swap 4 to the end, sift 3 (ok) | [3,1 \| 4,5,10] |
| end=1 | swap 3 to the end | [1 \| 3,4,5,10] |

## Complexity

- **Time:** O(n log n). O(n) build plus n extractions of O(log n) each. This holds in every case.
- **Space:** O(1). In place (iterative heapify avoids even the recursion stack).

## Edge Cases

- Empty array or a single element.
- All elements equal.
- Already sorted input: still O(n log n). There is no best-case speedup.
- Heap sort is **not stable**.

## Tips & Tricks

- Indices to memorize: `left = 2i+1`, `right = 2i+2`, `parent = (i-1)/2`, last internal node = `n/2 - 1`.
- Use a **max**-heap for ascending order. The max goes to the back each time.
- Building the heap bottom-up is O(n), not O(n log n). Interviewers like this question.
- Common bug: heapifying with the full size `n` after a swap instead of the shrunken `end`.

## Interview Follow-ups

- Why is bottom-up heap construction O(n)? (Most nodes are near the bottom and sift only a little.)
- Kth largest element with a size-k min-heap (LeetCode 215).
- Sort a k-sorted (nearly sorted) array in O(n log k).
- Heap sort vs quicksort: why quicksort is usually faster in practice (cache locality).
