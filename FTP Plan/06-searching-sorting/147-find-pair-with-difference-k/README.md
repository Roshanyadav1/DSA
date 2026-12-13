---
title: "Find pair with difference k"
number: 147
slug: 147-find-pair-with-difference-k
level: Core
difficulty: Easy
patterns: [two-pointers, sorting, hashing]
link: https://www.geeksforgeeks.org/problems/find-pair-given-difference1559/1
---

## Problem

Given an unsorted array `arr` and a non-negative integer `k`, determine whether there exist two
**different indices** `i != j` such that `arr[j] - arr[i] == k`. Return `true` or `false`.

- Input: `vector<int> arr`, `int k ≥ 0`
- Output: `bool`

## Example

```text
Input:  arr = [5,20,3,2,50,80], k = 78
Output: true     (80 - 2 = 78)

Input:  arr = [90,70,20,80,50], k = 45
Output: false
```

## Approach

After sorting, use two pointers `i < j` that both only move forward. If the difference is too
small, move `j` right to make it bigger. If it is too large, move `i` right to make it smaller.
Each pointer moves at most n times.
Brute force: check every pair, O(n²). An alternative is a hash set: for each `x`, look up
`x + k` and `x - k`, O(n) time and O(n) space. For `k = 0` it needs a frequency map.

1. Sort `arr`. Set `i = 0, j = 1`.
2. While `j < n`: if `i == j`, do `j++` and continue (the indices must differ, which matters when k = 0).
3. `d = arr[j] - arr[i]`. If `d == k`, return true. If `d < k`, `j++`. Else `i++`.
4. Return false.

## Dry Run

Sorted `arr = [2,3,5,20,50,80]`, `k = 78`

| i | j | arr[i] | arr[j] | diff | action |
|---|---|--------|--------|------|--------|
| 0 | 1 | 2 | 3 | 1 | < 78, so j++ |
| 0 | 2 | 2 | 5 | 3 | j++ |
| 0 | 3 | 2 | 20 | 18 | j++ |
| 0 | 4 | 2 | 50 | 48 | j++ |
| 0 | 5 | 2 | 80 | 78 | found, return **true** |

## Complexity

- **Time:** O(n log n) for the sort, plus O(n) for the two-pointer scan.
- **Space:** O(1) extra (O(log n) for the sort's recursion).

## Edge Cases

- `k = 0`: you need a duplicate value at different indices. The `i == j` guard handles it.
- Negative `k` in some versions: use `abs(k)`.
- Fewer than 2 elements: false.
- Large values: `arr[j] - arr[i]` can overflow `int` near the limits, so use `long long`.

## Tips & Tricks

- Sum pairs use pointers moving toward each other (opposite ends). **Difference** pairs use pointers moving in the **same direction**.
- Sorting first is the usual way to turn an O(n²) pair search into O(n log n).
- The hash-set version wins when the array is already given and you cannot modify it.
- Mistake: starting `j = i` or letting `i` overtake `j`, which pairs an element with itself.

## Interview Follow-ups

- **Count** the unique pairs with difference k (LeetCode 532, K-diff Pairs).
- Return all such pairs, or the pair indices in the original array.
- Pair with sum k (Two Sum): opposite-direction pointers or a hash map.
- Smallest absolute difference pair (sort, then compare adjacent elements).
