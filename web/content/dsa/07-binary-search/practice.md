---
title: Binary Search – Practice Set
type: practice
---

## Easy

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Binary Search | Exact match | https://leetcode.com/problems/binary-search/ | Closed interval `[lo, hi]`, `while (lo <= hi)`. |
| 2 | Search Insert Position | Lower bound | https://leetcode.com/problems/search-insert-position/ | First index with `a[i] >= target`; hi starts at n. |
| 3 | First Bad Version | First true | https://leetcode.com/problems/first-bad-version/ | `isBad` is F F F T T T. |
| 4 | Sqrt(x) | Search on answer | https://leetcode.com/problems/sqrtx/ | Last m with `m*m <= x`; use long long. |
| 5 | Guess Number Higher or Lower | Exact match | https://leetcode.com/problems/guess-number-higher-or-lower/ | The API tells you which half to drop. |
| 6 | Valid Perfect Square | Exact match on values | https://leetcode.com/problems/valid-perfect-square/ | Search m in [1, num]. |

## Medium

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Find First and Last Position of Element in Sorted Array | lower/upper bound | https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/ | Two searches: first `>= t`, first `> t`. |
| 2 | Search in Rotated Sorted Array | Modified BS | https://leetcode.com/problems/search-in-rotated-sorted-array/ | One half is always sorted. |
| 3 | Find Minimum in Rotated Sorted Array | Modified BS | https://leetcode.com/problems/find-minimum-in-rotated-sorted-array/ | Compare `a[mid]` with `a[hi]`. |
| 4 | Find Peak Element | Slope | https://leetcode.com/problems/find-peak-element/ | Go toward the bigger neighbour. |
| 5 | Koko Eating Bananas | Search on answer | https://leetcode.com/problems/koko-eating-bananas/ | Hours needed decreases as speed grows. |
| 6 | Capacity To Ship Packages Within D Days | Search on answer | https://leetcode.com/problems/capacity-to-ship-packages-within-d-days/ | lo = max weight, hi = sum. |
| 7 | Search a 2D Matrix | Index mapping | https://leetcode.com/problems/search-a-2d-matrix/ | Treat as 1D: `row = mid / cols`, `col = mid % cols`. |
| 8 | Single Element in a Sorted Array | Parity BS | https://leetcode.com/problems/single-element-in-a-sorted-array/ | Before the single, pairs start at even indices. |

## Hard

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Median of Two Sorted Arrays | Partition BS | https://leetcode.com/problems/median-of-two-sorted-arrays/ | Binary search the cut in the smaller array. |
| 2 | Split Array Largest Sum | Search on answer | https://leetcode.com/problems/split-array-largest-sum/ | Greedy check: count pieces with max sum ≤ mid. |
| 3 | Find in Mountain Array | Peak + 2 searches | https://leetcode.com/problems/find-in-mountain-array/ | Find peak, then BS ascending then descending. |
| 4 | Aggressive Cows (GFG) | Maximise min distance | https://www.geeksforgeeks.org/problems/aggressive-cows/1 | Last true of "can place cows with gap d". |
| 5 | Kth Smallest Element in a Sorted Matrix | BS on value + count | https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/ | Count elements ≤ mid with a staircase walk. |
| 6 | Find Minimum in Rotated Sorted Array II | Modified BS with duplicates | https://leetcode.com/problems/find-minimum-in-rotated-sorted-array-ii/ | When `a[mid] == a[hi]`, do `hi--`. |

## Revision Plan

| Day | What to do |
|---|---|
| Day 1 | Easy 1–4. Write the exact-match and first-true templates from memory and test on edge cases (n=1, target missing). |
| Day 3 | Medium 1–4 (bounds, rotated, peak). Explain which half you discard and why. |
| Day 7 | Medium 5–8 (search on answer + index tricks). Identify the monotonic predicate before coding. |
| Day 21 | Hard 1 and 2 under a 35-minute timer; redo any medium you failed. |
