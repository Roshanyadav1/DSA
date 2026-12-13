---
title: Arrays
slug: arrays
order: 1
summary: Forty array problems, from one-pass scans to prefix sums, two pointers, Kadane, hashing, heaps and range-query tables.
---

## Overview

This section builds the reflexes every other topic relies on: walking an array exactly once, keeping
the right "state so far", and recognising which tool turns an O(n²) brute force into O(n) or O(n log n).

Key patterns:

- **Linear scan / running best**: max, min, second largest, sum, average, sortedness (#1–#9).
- **Math & bit tricks**: `n(n+1)/2` and XOR to find a missing value (#10).
- **Two pointers**: reverse, move zeros, Dutch National Flag, merge, trapping rain water (#3, #12, #19, #22, #24).
- **Hashing / complement lookup**: frequency, two sum, pair counting, longest consecutive run (#4, #14, #18, #27).
- **Prefix / suffix sums and extremes**: equilibrium index, leaders, divisible subarrays, range sums (#17, #20, #26, #30, #36).
- **Kadane family**: max subarray, max product, circular max (#15, #25, #38).
- **Sliding window & monotonic deque**: subarray with given sum, smallest subarray, window maximum (#16, #33, #32).
- **Heaps / selection**: k-th largest and smallest (#34, #35).
- **Divide & conquer and binary search**: count inversions, median of two sorted arrays (#29, #31).
- **Greedy**: stock profit, minimum jumps (#39, #40).
- **Preprocessing for queries**: sparse table for O(1) RMQ (#37).

## Problems

| # | Problem | Level | Difficulty | Pattern | Animated |
|---|---------|-------|------------|---------|----------|
| 1 | [Find the largest element in an array](./001-find-the-largest-element-in-an-array/) | Basic | Easy | linear-scan | ▶ |
| 2 | [Find the smallest element in an array](./002-find-the-smallest-element-in-an-array/) | Basic | Easy | linear-scan | ▶ |
| 3 | [Reverse an array](./003-reverse-an-array/) | Basic | Easy | two-pointers | ▶ |
| 4 | [Find the frequency of elements](./004-find-the-frequency-of-elements/) | Basic | Easy | hashing | |
| 5 | [Find the sum of array elements](./005-find-the-sum-of-array-elements/) | Basic | Easy | linear-scan | |
| 6 | [Find the average of array elements](./006-find-the-average-of-array-elements/) | Basic | Easy | linear-scan | |
| 7 | [Check if array is sorted](./007-check-if-array-is-sorted/) | Basic | Easy | adjacent-comparison | |
| 8 | [Find the second largest element](./008-find-the-second-largest-element/) | Basic | Easy | linear-scan | ▶ |
| 9 | [Count even and odd numbers](./009-count-even-and-odd-numbers/) | Basic | Easy | counting | |
| 10 | [Find missing number in 1 to n](./010-find-missing-number-in-1-to-n/) | Basic | Easy | math, bit-manipulation | |
| 11 | [Rotate array by k steps](./011-rotate-array-by-k-steps/) | Intermediate | Medium | reversal | ▶ |
| 12 | [Move all zeros to end](./012-move-all-zeros-to-end/) | Intermediate | Easy | two-pointers | ▶ |
| 13 | [Find majority element (n/2 times)](./013-find-majority-element/) | Intermediate | Easy | boyer-moore-voting | ▶ |
| 14 | [Two Sum problem](./014-two-sum-problem/) | Intermediate | Easy | hashing | ▶ |
| 15 | [Kadane’s Algorithm (max subarray sum)](./015-kadanes-algorithm/) | Intermediate | Medium | kadane | ▶ |
| 16 | [Find subarray with given sum](./016-find-subarray-with-given-sum/) | Intermediate | Medium | sliding-window | |
| 17 | [Find equilibrium index](./017-find-equilibrium-index/) | Intermediate | Easy | prefix-sum | |
| 18 | [Count pairs with given sum](./018-count-pairs-with-given-sum/) | Intermediate | Easy | hashing | |
| 19 | [Sort 0s, 1s, 2s (Dutch National Flag)](./019-sort-0s-1s-2s/) | Intermediate | Medium | dutch-national-flag | ▶ |
| 20 | [Leaders in an array](./020-leaders-in-an-array/) | Intermediate | Easy | suffix-max | |
| 21 | [Find duplicate number (fast-slow pointer)](./021-find-duplicate-number/) | Intermediate | Medium | fast-slow-pointers | |
| 22 | [Merge two sorted arrays](./022-merge-two-sorted-arrays/) | Intermediate | Easy | two-pointers | |
| 23 | [Union and Intersection of arrays](./023-union-and-intersection-of-arrays/) | Intermediate | Easy | two-pointers, hashing | |
| 24 | [Trapping Rain Water problem](./024-trapping-rain-water-problem/) | Intermediate | Hard | two-pointers | ▶ |
| 25 | [Maximum product subarray](./025-maximum-product-subarray/) | Intermediate | Medium | kadane | |
| 26 | [Subarray sum divisible by k](./026-subarray-sum-divisible-by-k/) | Advanced | Medium | prefix-sum, hashing | |
| 27 | [Longest consecutive subsequence](./027-longest-consecutive-subsequence/) | Advanced | Medium | hashing | |
| 28 | [Minimum swaps to sort array](./028-minimum-swaps-to-sort-array/) | Advanced | Medium | cycle-decomposition | |
| 29 | [Count inversions in array](./029-count-inversions-in-array/) | Advanced | Hard | merge-sort | |
| 30 | [Maximum index difference](./030-maximum-index-difference/) | Advanced | Medium | prefix-min, suffix-max | |
| 31 | [Median of two sorted arrays](./031-median-of-two-sorted-arrays/) | Advanced | Hard | binary-search | |
| 32 | [Sliding window maximum](./032-sliding-window-maximum/) | Advanced | Hard | monotonic-deque | |
| 33 | [Smallest subarray with sum greater than X](./033-smallest-subarray-with-sum-greater-than-x/) | Advanced | Medium | sliding-window | |
| 34 | [Kth largest element](./034-kth-largest-element/) | Advanced | Medium | heap | ▶ |
| 35 | [Kth smallest element (Heap method)](./035-kth-smallest-element/) | Advanced | Medium | heap | |
| 36 | [Range sum query (Prefix/Suffix)](./036-range-sum-query/) | Advanced | Easy | prefix-sum | ▶ |
| 37 | [Sparse table for RMQ](./037-sparse-table-for-rmq/) | Advanced | Medium | sparse-table | |
| 38 | [Max circular subarray sum](./038-max-circular-subarray-sum/) | Advanced | Medium | kadane | |
| 39 | [Minimum number of jumps to reach end](./039-minimum-number-of-jumps-to-reach-end/) | Advanced | Medium | greedy | |
| 40 | [Maximum profit from stock prices](./040-maximum-profit-from-stock-prices/) | Advanced | Easy | greedy | |

## Study Order & Tips

Suggested order (grouped by pattern rather than strictly by number):

1. **Warm-up scans:** 1, 2, 8, 5, 6, 7, 9, 3, 4, 10.
2. **Two pointers & in-place:** 12, 11, 19, 22, 23, 24.
3. **Hashing:** 14, 18, 13, 27, 21.
4. **Prefix sums & running extremes:** 36, 17, 20, 40, 30, 26.
5. **Kadane family:** 15, 25, 38.
6. **Sliding window:** 16, 33, 32.
7. **Heaps, sorting tricks, D&C:** 34, 35, 28, 29, 31.
8. **Greedy & preprocessing:** 39, 37.

Tips:

- Before coding, say the brute force and its complexity out loud, then ask "what am I recomputing?"
  The answer usually names the pattern (running best, prefix sum, hash lookup, window).
- Initialise "best so far" with the first element or a true sentinel (`INT_MIN`, `LLONG_MIN`), never `0`.
- Default to `long long` for sums and products; overflow is the most common silent bug in this section.
- Sliding window only works when extending the window moves the sum in one direction (non-negative
  values). With negatives, switch to prefix sum + hash map.
- Two-pointer problems need a clear invariant (for example "everything left of `low` is 0"); write it
  down before moving pointers.
- For Kadane variants, decide what state each index carries (best ending here; for products, both
  max and min).
- Test every solution on: empty or single element, all equal, all negative, and the answer at the very
  first or very last index.
