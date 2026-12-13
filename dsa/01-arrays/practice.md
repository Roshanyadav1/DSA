---
title: Arrays – Practice Set
type: practice
---

## Easy

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Running Sum of 1d Array | Prefix sum | https://leetcode.com/problems/running-sum-of-1d-array/ | `a[i] += a[i-1]` in place. |
| 2 | Best Time to Buy and Sell Stock | Running min | https://leetcode.com/problems/best-time-to-buy-and-sell-stock/ | Track cheapest price so far. |
| 3 | Move Zeroes | Write pointer | https://leetcode.com/problems/move-zeroes/ | Compact non-zeros, then fill zeros. |
| 4 | Find Pivot Index | Prefix sum | https://leetcode.com/problems/find-pivot-index/ | `left == total - left - a[i]`. |
| 5 | Missing Number | Math / XOR | https://leetcode.com/problems/missing-number/ | `n(n+1)/2 - sum`. |
| 6 | Max Consecutive Ones | Single pass | https://leetcode.com/problems/max-consecutive-ones/ | Reset counter on 0. |
| 7 | Second Largest Element | Single pass | https://www.geeksforgeeks.org/problems/second-largest3735/1 | Keep `first` and `second`. |

## Medium

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Maximum Subarray | Kadane | https://leetcode.com/problems/maximum-subarray/ | Extend or restart. |
| 2 | Rotate Array | Reversal | https://leetcode.com/problems/rotate-array/ | Three reversals. |
| 3 | Merge Intervals | Sort + sweep | https://leetcode.com/problems/merge-intervals/ | Sort by start. |
| 4 | Product of Array Except Self | Prefix/suffix products | https://leetcode.com/problems/product-of-array-except-self/ | Left pass then right pass. |
| 5 | Maximum Product Subarray | Kadane variant | https://leetcode.com/problems/maximum-product-subarray/ | Track both max and min. |
| 6 | Spiral Matrix | 2D simulation | https://leetcode.com/problems/spiral-matrix/ | Shrink four boundaries. |
| 7 | Rotate Image | 2D in-place | https://leetcode.com/problems/rotate-image/ | Transpose, then reverse rows. |
| 8 | Insert Interval | Intervals | https://leetcode.com/problems/insert-interval/ | Three phases: before, overlap, after. |

## Hard

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | First Missing Positive | Index as hash | https://leetcode.com/problems/first-missing-positive/ | Place `x` at index `x-1`. |
| 2 | Trapping Rain Water | Prefix max / two pointers | https://leetcode.com/problems/trapping-rain-water/ | Water = min(maxL, maxR) − h. |
| 3 | Maximum Sum Circular Subarray | Kadane twice | https://leetcode.com/problems/maximum-sum-circular-subarray/ | total − minSubarray. |
| 4 | Count of Smaller Numbers After Self | Merge sort / BIT | https://leetcode.com/problems/count-of-smaller-numbers-after-self/ | Count during merge. |
| 5 | Best Time to Buy and Sell Stock III | State DP | https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iii/ | Four states: buy1, sell1, buy2, sell2. |

## Revision Plan

- **Day 1:** Solve all Easy problems; write prefix sum, Kadane and write-pointer templates from memory.
- **Day 3:** Redo Maximum Subarray, Rotate Array, Merge Intervals without notes; dry-run each on paper.
- **Day 7:** Solve 3 new Mediums (Product Except Self, Spiral Matrix, Maximum Product Subarray). Explain each aloud in < 2 minutes.
- **Day 21:** Timed mock (60 min): 1 Medium + 1 Hard from this list. Review any pattern you hesitated on.
