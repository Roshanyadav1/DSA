---
title: "Activity Selection Problem"
number: 234
slug: 234-activity-selection-problem
level: Greedy & Scheduling
related: dsa/16-greedy/problems/03-non-overlapping-intervals
difficulty: Easy
patterns: [greedy, intervals, sorting]
link: https://www.geeksforgeeks.org/problems/activity-selection-1587115620/1
---

> 📖 Full deep-dive with more approaches: [Non-overlapping Intervals](../../../dsa/16-greedy/problems/03-non-overlapping-intervals/)

## Problem

You are given `n` activities with `start[i]` and `finish[i]`. One person can do only one activity at a time. Return the **maximum number of activities** they can do. Following the GFG convention, a chosen activity must start **strictly after** the previous one finishes.

## Example

```text
Input:  start  = [1, 3, 0, 5, 8, 5]
        finish = [2, 4, 6, 7, 9, 9]
Output: 4
Explanation: (1,2) → (3,4) → (5,7) → (8,9)
```

## Approach

**Intuition:** Always pick the activity that **finishes earliest**. It leaves the most remaining time for everything else. Exchange argument: any optimal schedule can swap its first activity for the earliest-finishing one without losing anything. Repeat on what is left.

Brute force: try all subsets and keep the largest non-overlapping one, at O(2ⁿ · n).

1. Pair up `(start, finish)` and sort by `finish` ascending.
2. `lastEnd = -∞`, `count = 0`.
3. For each activity, if `start > lastEnd`, take it: `count++`, `lastEnd = finish`.
4. Return `count`. (Minimum removals to make the set non-overlapping = `n − count`, which is the related problem.)

## Dry Run

Sorted by finish: (1,2) (3,4) (0,6) (5,7) (8,9) (5,9)

| Activity | start > lastEnd? | lastEnd | count |
|----------|------------------|---------|-------|
| (1,2) | 1 > -∞ ✓ | 2 | 1 |
| (3,4) | 3 > 2 ✓ | 4 | 2 |
| (0,6) | 0 > 4 ✗ | 4 | 2 |
| (5,7) | 5 > 4 ✓ | 7 | 3 |
| (8,9) | 8 > 7 ✓ | 9 | 4 |
| (5,9) | 5 > 9 ✗ | 9 | 4 |

## Complexity

- **Time:** O(n log n) for the sort, plus a linear scan.
- **Space:** O(n) for the paired array.

## Edge Cases

- Touching intervals (`finish == next start`): allowed or not depending on the problem. GFG uses `>`, LeetCode 435 uses `>=`.
- Identical activities: only one can be chosen.
- One long activity covering everything plus many short ones: greedy picks the short ones.
- A single activity gives 1.

## Tips & Tricks

- "Max non-overlapping intervals" means **sort by end time**. Never sort by start or by length.
- Remember "finish first, free up the future".
- The same greedy gives *min arrows to burst balloons* (LeetCode 452) and *min removals* (LeetCode 435).
- Common mistake: sorting by start time. One early-starting long interval then blocks many others.

## Interview Follow-ups

- Return the chosen activities themselves (store their indices).
- Activities carry weights: weighted interval scheduling, solved with DP plus binary search.
- Multiple people or rooms: count the max overlap instead (Minimum Platforms, #232).
- Minimum intervals to remove (LeetCode 435) = `n − maxSelected`.
