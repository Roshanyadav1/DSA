---
title: "Kth smallest element (Quickselect)"
number: 146
slug: 146-kth-smallest-element
level: Core
difficulty: Medium
patterns: [quickselect, partition, heap]
link: https://leetcode.com/problems/kth-largest-element-in-an-array/
---

## Problem

Given an unsorted array `arr` and an integer `k` (1-based), return the **k-th smallest** element
without fully sorting the array.

- Input: `vector<int> arr`, `int k` (1 ≤ k ≤ n)
- Output: the element that would be at index `k-1` after sorting

## Example

```text
Input:  arr = [7,10,4,3,20,15], k = 3
Output: 7        (sorted: [3,4,7,10,15,20])

Input:  arr = [7,10,4,20,15], k = 4
Output: 15
```

## Approach

Quicksort's partition places the pivot at its **final sorted index** `p`. If `p == k-1`, you are
done. Otherwise the answer is entirely on **one** side, so recurse (or loop) only there. With a
random pivot the expected work is n + n/2 + n/4 + … = O(n).
Brute force: sort and index, O(n log n). Better: a max-heap of size k, O(n log k).

1. `target = k - 1`, `lo = 0`, `hi = n - 1`.
2. Loop: `p = partition(lo, hi)` (Lomuto with a random pivot).
3. If `p == target`, return `a[p]`. If `p < target`, set `lo = p + 1`, else `hi = p - 1`.

## Dry Run

`arr = [7,10,4,3,20,15]`, `k = 3`, so target index = 2. For the trace the pivot is the last element.

| lo | hi | pivot | array after partition | p | action |
|----|----|-------|-----------------------|---|--------|
| 0 | 5 | 15 | [7,10,4,3,15,20] | 4 | 4 > 2, so hi = 3 |
| 0 | 3 | 3 | [3,10,4,7,15,20] | 0 | 0 < 2, so lo = 1 |
| 1 | 3 | 7 | [3,4,7,10,15,20] | 2 | p == 2, return **7** |

## Complexity

- **Time:** O(n) expected (geometric series), O(n²) worst case (very unlikely with a random pivot).
- **Space:** O(1). Iterative and in place (it modifies the array; copy it first if that matters).

## Edge Cases

- `k = 1` (minimum) or `k = n` (maximum).
- Duplicates: still correct, because partition uses `<` and equal values go to the right side.
- A single element.
- The input order is destroyed. Take the array by value if the caller needs it unchanged.

## Tips & Tricks

- "K-th smallest/largest", "top k", "median": think quickselect (O(n) average) or a heap (O(n log k)).
- K-th **largest** is the (n−k+1)-th smallest.
- Heap rule: use a **max**-heap of size k for the k-th **smallest** (the top is the answer). It is the opposite of what intuition suggests.
- `std::nth_element` is a built-in quickselect.
- Mistake: recursing into both sides. That turns it back into quicksort.

## Interview Follow-ups

- Worst-case O(n) selection: median of medians.
- K-th smallest in a stream: a heap of size k, since quickselect needs all the data.
- K Closest Points to Origin (LeetCode 973), Top K Frequent Elements (LeetCode 347).
- K-th smallest in a sorted matrix (binary search on the value range).
