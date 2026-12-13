---
title: "Minimum Platforms Problem"
number: 232
slug: 232-minimum-platforms-problem
level: Greedy & Scheduling
difficulty: Medium
patterns: [greedy, sorting, two-pointers]
link: https://www.geeksforgeeks.org/problems/minimum-platforms-1587115620/1
---

## Problem

You are given the arrival times `arr[]` and departure times `dep[]` of `n` trains at a station (times as `HHMM` integers, with `arr[i] ≤ dep[i]`). Find the **minimum number of platforms** needed so that no train waits. A train occupies a platform from its arrival to its departure, **inclusive**. If one train arrives at the same minute another leaves, they need different platforms.

## Example

```text
Input:  arr = [900, 940, 950, 1100, 1500, 1800]
        dep = [910, 1200, 1120, 1130, 1900, 2000]
Output: 3
Explanation: Between 1100 and 1120, the trains arriving at 940, 950 and 1100 are all present.
```

```text
Input:  arr = [900, 1100, 1235], dep = [1000, 1200, 1240]
Output: 1
```

## Approach

**Intuition:** The answer is the **maximum number of trains present at the same moment**. Only the *order* of events matters, not which train is which. So sort arrivals and departures **separately** and sweep through time with two pointers. An arrival adds one platform and a departure frees one. The peak count is the answer.

Brute force: for each train, count how many other intervals overlap its arrival time and take the max. That is O(n²).

1. Sort `arr` and `dep` independently.
2. `i = 0` (next arrival), `j = 0` (next departure), `cur = 0`, `best = 0`.
3. While `i < n`: if `arr[i] <= dep[j]`, a train arrives before or at the same time as the earliest leaver, so `cur++`, `i++`, and update `best`. Otherwise one train leaves: `cur--`, `j++`.
4. Return `best`.

(Use `<` instead of `<=` if a platform freed at time t can be reused at time t.)

## Dry Run

Sorted `arr = [900,940,950,1100,1500,1800]`, sorted `dep = [910,1120,1130,1200,1900,2000]`.

| Event | i | j | cur | best |
|-------|---|---|-----|------|
| arr 900 ≤ 910 | 1 | 0 | 1 | 1 |
| 940 > 910 → dep | 1 | 1 | 0 | 1 |
| arr 940 ≤ 1120 | 2 | 1 | 1 | 1 |
| arr 950 ≤ 1120 | 3 | 1 | 2 | 2 |
| arr 1100 ≤ 1120 | 4 | 1 | 3 | **3** |
| 1500 > 1120, 1130, 1200 → 3 deps | 4 | 4 | 0 | 3 |
| arr 1500 ≤ 1900 | 5 | 4 | 1 | 3 |
| arr 1800 ≤ 1900 | 6 | 4 | 2 | 3 |

## Complexity

- **Time:** O(n log n), for the two sorts plus a linear sweep.
- **Space:** O(1) extra if sorting in place (O(n) if you must copy the inputs).

## Edge Cases

- A single train needs 1 platform.
- Arrival equal to another train's departure counts as a conflict under the GFG convention (`<=`).
- All trains overlap, so the answer is `n`.
- Trains crossing midnight need times converted to minutes on a continuous scale.

## Tips & Tricks

- "Max simultaneous overlaps" (platforms, meeting rooms, CPU count) is solved with **sort the starts and ends separately, then sweep**.
- It is safe to separate the arrays because we only count *how many* trains are present, never *which* ones.
- Alternative: a min-heap of end times (Meeting Rooms II), or a difference array when times are small (`0..2359`).
- Common mistake: picking `<` or `<=` without checking how the problem defines touching intervals.

## Interview Follow-ups

- Meeting Rooms II (LeetCode 253): the same problem with intervals.
- Also return which platform each train gets (min-heap of `(endTime, platformId)`).
- Multiple stations or days: times wrap around midnight.
- Car Pooling (LeetCode 1094): weighted overlaps with capacity.
