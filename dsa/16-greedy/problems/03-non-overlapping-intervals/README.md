---
title: Non-overlapping Intervals
slug: non-overlapping-intervals
difficulty: Medium
order: 3
patterns: [greedy, intervals, sorting]
companies: [Meta, Amazon, Google, Microsoft, Bloomberg]
leetcode: https://leetcode.com/problems/non-overlapping-intervals/
---

## Problem

Given intervals `[start, end]`, return the **minimum number of intervals to remove** so that the
rest do not overlap. Intervals that only touch (`[1,2]` and `[2,3]`) are **not** overlapping.

## Examples

```text
Input:  intervals = [[1,2],[2,3],[3,4],[1,3]]
Output: 1
Explanation: Remove [1,3]; the rest [1,2],[2,3],[3,4] don't overlap.
```

```text
Input:  intervals = [[1,2],[1,2],[1,2]]
Output: 2
Explanation: Keep one copy, remove the other two.
```

```text
Input:  intervals = [[1,2],[2,3]]
Output: 0
Explanation: They only touch at 2 — already non-overlapping.
```

## Constraints

- `1 <= intervals.length <= 10^5`
- `intervals[i].length == 2`
- `-5 * 10^4 <= start < end <= 5 * 10^4`

## Intuition

Minimum removed = `n − maximum number we can keep`. Keeping the most non-overlapping intervals is
the classic **activity selection** problem.

Greedy rule: **always keep the interval that ends earliest**. An early end leaves the most room
for everything after it.

Exchange argument: let `OPT` be any max set of kept intervals, and let `a` be the
earliest-ending interval overall. If `OPT`'s first interval `b ≠ a`, replace `b` with `a`. Since
`end(a) ≤ end(b)`, `a` can't overlap anything that came after `b` → still valid, same size. So
some optimal solution starts with `a`; recurse on the intervals starting at or after `end(a)`.

Why not sort by start? `[[1,10],[2,3],[4,5]]`: start-first keeps `[1,10]` (1 kept), but
`[2,3],[4,5]` keeps 2.

## Approach 1: Brute Force

Try every subset of intervals, check if it is non-overlapping, keep the largest → `O(2^n · n)`.

A better non-greedy option: sort by start and use **LIS-style DP** — `dp[i]` = max kept ending
with interval `i` = `1 + max dp[j]` for `end[j] <= start[i]` → `O(n²)`; too slow for `10^5`.

## Approach 2: Optimal

1. Sort intervals by **end** ascending.
2. `lastEnd = -∞`, `kept = 0`.
3. For each interval `[s, e]`:
   - If `s >= lastEnd` → no overlap with the last kept one: keep it, `kept++`, `lastEnd = e`.
   - Else → overlaps: remove it (we already kept one that ends earlier — better for the future).
4. Return `n − kept`.

## Dry Run

Example 1 sorted by end: `[1,2], [2,3], [1,3], [3,4]`

| step | interval | lastEnd before | s >= lastEnd? | action | lastEnd after | removed |
|---|---|---|---|---|---|---|
| 1 | [1,2] | −∞ | yes | keep | 2 | 0 |
| 2 | [2,3] | 2 | 2 ≥ 2 yes | keep | 3 | 0 |
| 3 | [1,3] | 3 | 1 ≥ 3 no | remove | 3 | 1 |
| 4 | [3,4] | 3 | 3 ≥ 3 yes | keep | 4 | 1 |

Kept 3 of 4 → removed **1**.

## Complexity

- **Time:** `O(n log n)` for sorting + `O(n)` scan.
- **Space:** `O(1)` extra beyond the sort (`O(log n)` recursion inside `std::sort`).

## Edge Cases

- Single interval → 0.
- Identical intervals → keep one, remove `n − 1`.
- Touching endpoints are fine (`>=`, not `>`).
- Negative coordinates → initialise `lastEnd` with `INT_MIN`, not 0.
- Nested intervals (`[1,10]` containing `[2,3]`) → the inner one ends first, so it's kept.

## Follow-ups & Interview Tips

- **Minimum Number of Arrows to Burst Balloons:** same greedy; there touching *does* count as
  overlapping (use `>`), answer = number of groups.
- **Merge Intervals:** sort by **start** instead — different goal (union, not selection).
- **Meeting Rooms II:** minimum rooms = max overlap depth → sort starts/ends or min-heap.
- **Weighted interval scheduling** (each interval has a value): greedy fails → DP + binary search.
- Say "this is activity selection; I'll sort by end" — naming the classic shows experience.

## Related Problems

- [Minimum Number of Arrows to Burst Balloons](https://leetcode.com/problems/minimum-number-of-arrows-to-burst-balloons/)
- [Merge Intervals](https://leetcode.com/problems/merge-intervals/)
- [Meeting Rooms II](https://leetcode.com/problems/meeting-rooms-ii/)
- [Maximum Length of Pair Chain](https://leetcode.com/problems/maximum-length-of-pair-chain/)
- [N meetings in one room (GFG)](https://www.geeksforgeeks.org/problems/n-meetings-in-one-room-1587115620/1)
