---
title: Heaps & Priority Queues – Practice Set
type: practice
---

## Easy

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Kth Largest Element in a Stream | Size-k min-heap | https://leetcode.com/problems/kth-largest-element-in-a-stream/ | Keep only the k largest; top is the answer. |
| 2 | Last Stone Weight | Max-heap simulation | https://leetcode.com/problems/last-stone-weight/ | Pop two, push the difference. |
| 3 | Relative Ranks | Max-heap / sort | https://leetcode.com/problems/relative-ranks/ | Pop in order and assign ranks. |
| 4 | The K Weakest Rows in a Matrix | Heap of (count, row) | https://leetcode.com/problems/the-k-weakest-rows-in-a-matrix/ | Pair comparisons break ties by index. |
| 5 | Minimum Cost of Ropes (GFG) | Greedy min-heap | https://www.geeksforgeeks.org/problems/minimum-cost-of-ropes-1587115620/1 | Always merge the two smallest. |
| 6 | Take Gifts From the Richest Pile | Max-heap | https://leetcode.com/problems/take-gifts-from-the-richest-pile/ | Pop max, push floor(sqrt). |

## Medium

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Kth Largest Element in an Array | Top-K / quickselect | https://leetcode.com/problems/kth-largest-element-in-an-array/ | Min-heap of size k. |
| 2 | Top K Frequent Elements | Hashmap + heap / buckets | https://leetcode.com/problems/top-k-frequent-elements/ | Heap on (freq, value). |
| 3 | K Closest Points to Origin | Size-k max-heap | https://leetcode.com/problems/k-closest-points-to-origin/ | Compare squared distances. |
| 4 | Task Scheduler | Greedy max-heap | https://leetcode.com/problems/task-scheduler/ | Process in cycles of n+1. |
| 5 | Reorganize String | Max-heap of counts | https://leetcode.com/problems/reorganize-string/ | Hold back the last used char for one turn. |
| 6 | Kth Smallest Element in a Sorted Matrix | K-way merge | https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/ | Heap of row heads; pop k times. |
| 7 | Meeting Rooms II (GFG: Minimum Platforms) | Min-heap of end times | https://www.geeksforgeeks.org/problems/minimum-platforms-1587115620/1 | Reuse a room if earliest end <= start. |
| 8 | Find K Pairs with Smallest Sums | K-way merge | https://leetcode.com/problems/find-k-pairs-with-smallest-sums/ | Start with (i, 0) for each i. |

## Hard

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Merge k Sorted Lists | K-way merge | https://leetcode.com/problems/merge-k-sorted-lists/ | Heap holds one node per list. |
| 2 | Find Median from Data Stream | Two heaps | https://leetcode.com/problems/find-median-from-data-stream/ | Max-heap low half, min-heap high half. |
| 3 | Sliding Window Median | Two heaps + lazy delete / multiset | https://leetcode.com/problems/sliding-window-median/ | Use a multiset with a mid iterator. |
| 4 | IPO | Two heaps (greedy) | https://leetcode.com/problems/ipo/ | Unlock projects by capital, pick max profit. |
| 5 | Smallest Range Covering Elements from K Lists | K-way merge + max tracking | https://leetcode.com/problems/smallest-range-covering-elements-from-k-lists/ | Range = [heap min, current max]. |
| 6 | Trapping Rain Water II | Min-heap BFS from borders | https://leetcode.com/problems/trapping-rain-water-ii/ | Always expand from the lowest wall. |
| 7 | Minimum Number of Refueling Stops | Greedy max-heap | https://leetcode.com/problems/minimum-number-of-refueling-stops/ | Refuel retroactively from the largest passed station. |

## Revision Plan

| Day | What to do |
|---|---|
| Day 1 | Implement a min-heap by hand (push/pop). Solve all Easy + Kth Largest Element. |
| Day 3 | Top K Frequent (heap and bucket versions), K Closest Points, Task Scheduler. |
| Day 7 | Merge k Sorted Lists, Find Median from Data Stream, Kth Smallest in Sorted Matrix. |
| Day 21 | Timed: Sliding Window Median (40 min) + IPO (25 min). Re-explain O(n) heapify proof. |
