---
title: Searching & Sorting
slug: searching-sorting
order: 6
summary: Binary search in all its forms (index, boundary, rotated, on the answer) plus the core sorting algorithms and selection.
---

## Overview

This section trains you to turn "find something" problems into **O(log n)** searches and to
write the classic sorts from memory, including the linear-time ones. Key patterns:

- **Classic binary search**: a closed window `[lo, hi]` over a sorted array (#131, #149).
- **Boundary search (lower/upper bound)**: on a match, keep searching instead of stopping (#132, #133).
- **Modified binary search**: decide which half is sorted or which way the slope goes (#135, #137).
- **Partition search**: binary search a cut position, not a value (#136).
- **Binary search on the answer**: guess the answer, check it greedily, and use monotonicity (#134, #138, #139, #140, #148, #150).
- **Comparison sorts**: quick (partition), merge (divide and merge), heap (in-place heap) (#141–#143).
- **Non-comparison sorts**: counting and radix, O(n + k) (#144, #145).
- **Selection and pairs**: quickselect (#146), sort + two pointers (#147).

## Problems

| # | Problem | Level | Difficulty | Pattern | Animated |
|---|---------|-------|------------|---------|----------|
| 131 | [Binary Search](./131-binary-search/) | Core | Easy | binary-search | ▶ |
| 132 | [First and last occurrence of an element](./132-first-and-last-occurrence-of-an-element/) | Core | Medium | binary-search, lower-bound | |
| 133 | [Count occurrences using binary search](./133-count-occurrences-using-binary-search/) | Core | Easy | binary-search, lower-bound | |
| 134 | [Find square root using binary search](./134-find-square-root-using-binary-search/) | Core | Easy | binary-search-on-answer | |
| 135 | [Search in rotated sorted array](./135-search-in-rotated-sorted-array/) | Core | Medium | modified-binary-search | |
| 136 | [Median of two sorted arrays](./136-median-of-two-sorted-arrays/) | Core | Hard | binary-search, partition | |
| 137 | [Find peak element](./137-find-peak-element/) | Core | Medium | binary-search | |
| 138 | [Aggressive cows (binary search on answer)](./138-aggressive-cows/) | Core | Medium | binary-search-on-answer, greedy | |
| 139 | [Book allocation problem](./139-book-allocation-problem/) | Core | Medium | binary-search-on-answer, greedy | |
| 140 | [Painter’s partition problem](./140-painters-partition-problem/) | Core | Hard | binary-search-on-answer, greedy | |
| 141 | [QuickSort implementation](./141-quicksort-implementation/) | Core | Medium | sorting, partition | ▶ |
| 142 | [MergeSort implementation](./142-mergesort-implementation/) | Core | Medium | sorting, divide-and-conquer | ▶ |
| 143 | [HeapSort implementation](./143-heapsort-implementation/) | Core | Medium | sorting, heap | |
| 144 | [Counting sort](./144-counting-sort/) | Core | Easy | sorting, counting | |
| 145 | [Radix sort](./145-radix-sort/) | Core | Medium | sorting, counting | |
| 146 | [Kth smallest element (Quickselect)](./146-kth-smallest-element/) | Core | Medium | quickselect, partition | |
| 147 | [Find pair with difference k](./147-find-pair-with-difference-k/) | Core | Easy | two-pointers, sorting | |
| 148 | [Maximum number of pages allocation](./148-maximum-number-of-pages-allocation/) | Core | Hard | binary-search-on-answer, greedy | |
| 149 | [Search in infinite sorted array](./149-search-in-infinite-sorted-array/) | Core | Medium | binary-search, exponential-search | |
| 150 | [Minimum time to complete trips](./150-minimum-time-to-complete-trips/) | Core | Medium | binary-search-on-answer | |

## Study Order & Tips

Suggested order:

1. **Binary search basics:** 131 → 132 → 133 → 149
2. **Modified binary search:** 135 → 137 → 136
3. **Binary search on the answer:** 134 → 150 → 139 → 140 → 148 → 138
4. **Sorting:** 142 → 141 → 146 → 143 → 144 → 145
5. **Pairs:** 147

Tips:

- Pick **one** binary-search template per goal and never mix them: `[lo, hi]` with `lo <= hi` for exact matches, and `[lo, hi)` with `lo < hi` / `hi = mid` for boundaries.
- Always write `mid = lo + (hi - lo) / 2`, and use `long long` whenever you square or sum values.
- "Minimize the maximum" or "maximize the minimum" almost always means binary search on the answer with a greedy `feasible(x)` check.
- For binary search on the answer, set `lo`/`hi` to the tightest values you can justify (e.g. `max(arr)` and `sum(arr)`) so the check needs no special cases.
- Binary search needs a **monotonic predicate**, not necessarily a sorted array (peak element, rotated array).
- Know the trade-offs: merge sort is stable with guaranteed O(n log n); quicksort is fastest in practice; heap sort is in place with O(1) space; counting and radix sort are linear for bounded integer keys.
- Partition is a reusable tool: quicksort, quickselect, and 3-way (Dutch flag) partitioning all use it.
- When in doubt, dry-run a 2-element window. Most off-by-one bugs show up there.
