---
title: "Counting sort"
number: 144
slug: 144-counting-sort
level: Core
difficulty: Easy
patterns: [sorting, counting]
link: https://www.geeksforgeeks.org/problems/counting-sort/1
---

## Problem

Sort an array of integers whose values lie in a **small range** `[min, max]` in linear time,
without comparing elements. The sort must be **stable** (equal values keep their original
order), which is what radix sort relies on.

- Input: `vector<int> arr` (may contain negatives), range `k = max - min + 1` reasonably small
- Output: a sorted copy of `arr`

## Example

```text
Input:  arr = [4,2,2,8,3,3,1]
Output: [1,2,2,3,3,4,8]

Input:  arr = [-5,-10,0,-3,8,5,-1,10]
Output: [-10,-5,-3,-1,0,5,8,10]
```

## Approach

If you know that `c` elements are **≤ v**, then the last copy of `v` belongs at index `c - 1`.
Counting how often each value occurs, then taking prefix sums, gives exactly those positions,
with no comparisons at all. That is how it beats the Ω(n log n) lower bound for comparison sorts.
Brute force: any comparison sort, O(n log n).

1. Find `mn` and `mx`. Create `count` of size `mx - mn + 1`. Offsetting by `mn` handles negatives.
2. For each `x`, increment `count[x - mn]`.
3. Prefix sums: `count[v] += count[v-1]`. Now `count[v]` = number of elements ≤ v.
4. Walk the input **right to left**: `out[--count[x - mn]] = x`. Going right to left keeps it stable.

## Dry Run

`arr = [4,2,2,8,3,3,1]`, mn = 1, mx = 8

| value | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|-------|---|---|---|---|---|---|---|---|
| count | 1 | 2 | 2 | 1 | 0 | 0 | 0 | 1 |
| prefix (≤ v) | 1 | 3 | 5 | 6 | 6 | 6 | 6 | 7 |

Placing from the right: 1 goes to index 0, 3 to index 4, the next 3 to index 3, 8 to index 6, ...
giving `[1,2,2,3,3,4,8]`.

## Complexity

- **Time:** O(n + k). One pass to count, one over the range, one to place.
- **Space:** O(n + k). The output array and the count array.

## Edge Cases

- Negative numbers: offset by `min` (the second example).
- A huge range (e.g. values up to 10⁹) makes `count` too large, so use a comparison sort or radix sort.
- Empty array.
- All elements equal: `k = 1`.

## Tips & Tricks

- Recognize it: "values in range 0..k", "ages", "grades", "characters", "sort 0s, 1s and 2s".
- The prefix-sum + right-to-left placement version is stable. The simpler "rewrite each value count times" version only works for plain integers, not records.
- It is not in place, and it is only worth it when k is O(n).
- Mistake: iterating left to right in the placement loop breaks stability, which breaks radix sort.

## Interview Follow-ups

- Sort Colors (LeetCode 75): counting sort, or the one-pass Dutch national flag.
- Use counting sort as the digit sort inside radix sort (#145).
- H-Index (LeetCode 274), which uses counting buckets.
- Sort the characters of a string by frequency (LeetCode 451).
