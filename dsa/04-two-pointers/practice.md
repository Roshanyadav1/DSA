---
title: Two Pointers – Practice Set
type: practice
---

## Easy

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Two Sum II - Input Array Is Sorted | Converging | https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/ | Move by comparing sum to target. |
| 2 | Remove Duplicates from Sorted Array | Read/write | https://leetcode.com/problems/remove-duplicates-from-sorted-array/ | Compare with last written. |
| 3 | Remove Element | Read/write | https://leetcode.com/problems/remove-element/ | Keep `a[r] != val`. |
| 4 | Merge Sorted Array | Merge from the back | https://leetcode.com/problems/merge-sorted-array/ | Fill from index m+n−1. |
| 5 | Squares of a Sorted Array | Converging | https://leetcode.com/problems/squares-of-a-sorted-array/ | Largest square is at an end. |
| 6 | Is Subsequence | Same direction | https://leetcode.com/problems/is-subsequence/ | Advance i only on match. |
| 7 | Reverse String | Converging | https://leetcode.com/problems/reverse-string/ | Swap and move inward. |

## Medium

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Container With Most Water | Move shorter side | https://leetcode.com/problems/container-with-most-water/ | Width shrinks; only a taller wall helps. |
| 2 | 3Sum | Fix + converging | https://leetcode.com/problems/3sum/ | Sort, skip duplicates. |
| 3 | 3Sum Closest | Fix + converging | https://leetcode.com/problems/3sum-closest/ | Track min `|sum − target|`. |
| 4 | Sort Colors | Dutch national flag | https://leetcode.com/problems/sort-colors/ | low / mid / high pointers. |
| 5 | Remove Duplicates from Sorted Array II | Read/write | https://leetcode.com/problems/remove-duplicates-from-sorted-array-ii/ | Compare with `a[w−2]`. |
| 6 | 4Sum | Fix two + converging | https://leetcode.com/problems/4sum/ | Use `long long` for sums. |
| 7 | Boats to Save People | Greedy + converging | https://leetcode.com/problems/boats-to-save-people/ | Pair heaviest with lightest. |

## Hard

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Trapping Rain Water | Converging with maxes | https://leetcode.com/problems/trapping-rain-water/ | Process side with smaller max. |
| 2 | Minimum Window Substring | Sliding window (same direction) | https://leetcode.com/problems/minimum-window-substring/ | Expand r, shrink l while valid. |
| 3 | Count Triplets with Sum Smaller than X (GFG) | Fix + converging counting | https://www.geeksforgeeks.org/problems/count-triplets-with-sum-smaller-than-x5549/1 | When sum < X, add `r − l` at once. |
| 4 | Shortest Unsorted Continuous Subarray | Two scans | https://leetcode.com/problems/shortest-unsorted-continuous-subarray/ | Track running max from left, min from right. |
| 5 | Median of Two Sorted Arrays | Partition / binary search | https://leetcode.com/problems/median-of-two-sorted-arrays/ | Merge-style is O(n+m); optimal is O(log min). |

## Revision Plan

- **Day 1:** All Easy problems; write converging and read/write templates from memory.
- **Day 3:** Redo 3Sum and Container With Most Water without notes; explain the correctness argument aloud.
- **Day 7:** Sort Colors, 4Sum, 3Sum Closest. Trapping Rain Water with all three methods (prefix max, stack, two pointers).
- **Day 21:** Timed (60 min): one Hard + one Medium from this list; review any duplicate-handling bugs.
