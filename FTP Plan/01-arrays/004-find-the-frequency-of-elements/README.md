---
title: "Find the frequency of elements"
number: 4
slug: 004-find-the-frequency-of-elements
level: Basic
difficulty: Easy
patterns: [hashing, counting]
link: https://www.geeksforgeeks.org/problems/frequency-of-array-elements-1587115620/1
---

## Problem

Given an array `arr` of `n` integers, report how many times each **distinct** value occurs.

- **Input:** an integer array `arr`.
- **Output:** each distinct value with its count (here: in order of first appearance).

## Example

```text
Input:  arr = [10, 20, 20, 10, 10, 20, 5, 20]
Output: 10 -> 3
        20 -> 4
        5  -> 1
```

## Approach

**Intuition:** counting means "value → how many". A hash map gives O(1) average lookup by value, so
one pass that does `cnt[x]++` for every element builds the whole frequency table. To print in
first-appearance order, print a value the first time you meet it on a second pass and then mark it
done.

Brute force: for each element, scan the whole array counting matches, O(n²) time, O(1) space
(use a `visited` flag to avoid printing a value twice).

Optimal (hash map):

1. Pass 1: for each `x` in `arr`, `cnt[x]++`.
2. Pass 2: for each `x` in `arr`, if `cnt[x] > 0`, output `(x, cnt[x])` and set `cnt[x] = 0` so it
   isn't printed again.

If the values are small and non-negative (for example `0..1e6`), a plain `vector<int> cnt(maxV+1)`
replaces the map and is faster.

## Dry Run

`arr = [10, 20, 20, 10, 10, 20, 5, 20]`, pass 1 builds the map:

| i | x  | cnt after                    |
|---|----|------------------------------|
| 0 | 10 | {10:1}                       |
| 1 | 20 | {10:1, 20:1}                 |
| 2 | 20 | {10:1, 20:2}                 |
| 3 | 10 | {10:2, 20:2}                 |
| 4 | 10 | {10:3, 20:2}                 |
| 5 | 20 | {10:3, 20:3}                 |
| 6 | 5  | {10:3, 20:3, 5:1}            |
| 7 | 20 | {10:3, 20:4, 5:1}            |

Pass 2 prints `10→3`, `20→4`, `5→1` and zeroes each after printing.

## Complexity

- **Time:** O(n) average, two passes with O(1) average hash operations.
- **Space:** O(d), where `d` is the number of distinct values.

## Edge Cases

- All elements equal: one line, count `n`.
- All distinct: every count is `1`.
- Negative values: fine with a hash map; a counting array would need an offset.
- Order matters? Use `map<int,int>` for sorted output (O(n log n)), or the two-pass trick for
  first-appearance order.

## Tips & Tricks

- "How many times", "duplicates", "most frequent", "anagram" all start with a **frequency map**.
- `unordered_map` is O(1) average but unordered; `map` is sorted but O(log n) per operation.
- Small value range means a counting array (no hashing overhead).
- If the array is sorted, count runs of equal values with no extra space.
- Common mistake: iterating the `unordered_map` and expecting input order.

## Interview Follow-ups

- Find the element with the highest frequency (track max while counting).
- Top-k frequent elements (heap or bucket sort).
- Count frequencies in O(1) extra space when values are in `1..n` (use the array itself as the map).
- First non-repeating element (count, then scan in order).
