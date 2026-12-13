---
title: "Count pairs with given sum"
number: 18
slug: 018-count-pairs-with-given-sum
level: Intermediate
difficulty: Easy
patterns: [hashing, complement-lookup]
link: https://www.geeksforgeeks.org/problems/count-pairs-with-given-sum5022/1
---

## Problem

Given an integer array `arr` and an integer `k`, count the pairs of **indices** `(i, j)` with
`i < j` and `arr[i] + arr[j] == k`. Equal values at different indices count as different pairs.

- Input: `arr`, `k`
- Output: the number of pairs

## Example

```text
Input:  arr = [1, 5, 7, -1, 5], k = 6
Output: 3          ((1,5), (1,5) using the second 5, (7,-1))

Input:  arr = [1, 1, 1, 1], k = 2
Output: 6          (choose any 2 of the 4 ones: C(4,2) = 6)
```

## Approach

Brute force: check all pairs `i < j`, which is O(n²).

Intuition: this is Two Sum, but you **count** instead of stopping at the first match. When you
reach `arr[j]`, every earlier occurrence of `k - arr[j]` forms one valid pair with it. A frequency
map of the values seen so far gives that number in O(1). Each pair is counted exactly once, at its
right-hand element.

1. `freq = {}`, `count = 0`.
2. For each `x` in `arr`: add `freq[k - x]` to `count`.
3. Then do `freq[x]++` (after the lookup, so `x` never pairs with itself).
4. Return `count`.

Alternative: sort, then use two pointers with careful handling of duplicates. That is O(n log n) time and O(1) extra space.

## Dry Run

`arr = [1, 5, 7, -1, 5]`, `k = 6`

| x | need = 6 - x | freq[need] | count | freq after |
|---|---|---|---|---|
| 1 | 5 | 0 | 0 | {1:1} |
| 5 | 1 | 1 | 1 | {1:1, 5:1} |
| 7 | -1 | 0 | 1 | {1:1, 5:1, 7:1} |
| -1 | 7 | 1 | 2 | {..., -1:1} |
| 5 | 1 | 1 | **3** | {1:1, 5:2, 7:1, -1:1} |

## Complexity

- Time: **O(n)** on average, one pass with O(1) hash operations.
- Space: **O(n)** for the frequency map.

## Edge Cases

- All elements equal with `2x == k`: the answer is `C(n,2)`, which grows fast, so use `long long`.
- No pairs: `0`.
- Fewer than 2 elements: `0`.
- Negative numbers and zero work normally.

## Tips & Tricks

- Signal: "count pairs with sum/difference/XOR = k" calls for a frequency map of what is behind you.
- Memory hook: "each new element asks how many partners are already waiting."
- Look up **before** inserting to avoid self-pairs and double counting.
- Common mistake: building the full map first and then dividing by 2. That breaks when `x == k - x`.

## Interview Follow-ups

- Count only **distinct value** pairs (use a set, or sort + two pointers while skipping duplicates).
- Count pairs with difference `k`.
- Count triplets with a given sum.
- Count pairs with sum `< k` in a sorted array (two pointers, add `r - l` at a time).
