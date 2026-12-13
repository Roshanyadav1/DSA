---
title: "Ninja Training Problem"
number: 224
slug: 224-ninja-training-problem
level: Advanced
difficulty: Medium
patterns: [2d-dp, dp-with-last-choice]
link: https://www.geeksforgeeks.org/problems/geeks-training/1
---

## Problem

A ninja trains for `n` days. Each day he does exactly **one of 3 activities** (running, fighting,
learning), and `points[i][a]` is the merit for doing activity `a` on day `i`. He **cannot do the
same activity on two consecutive days**. Return the maximum total merit.
(Called "Geek's Training" on GFG.)

- **Input:** `points[n][3]`
- **Output:** maximum total points

## Example

```text
Input:  points = [[10, 40, 70],
                  [20, 50, 80],
                  [30, 60, 90]]
Output: 210      (70 → 50 → 90)

Input:  points = [[1, 2, 5], [3, 1, 1], [3, 3, 3]]
Output: 11       (5 → 3 → 3)
```

## Approach

Picking the best activity each day is wrong: on `[[10, 50, 1], [5, 100, 11]]` greedy takes
50, then 100 is blocked, so it gets 50 + 11 = 61, while 10 + 100 = 110 is optimal. Today's
choice depends on what was done yesterday, so remember the **previous day's activity**: the
state is (day, activity).

**Brute force:** try all `3 · 2ⁿ⁻¹` valid schedules, exponential.

**DP formulation**
- **State:** `dp[i][a]` = max points for days `0..i` if activity `a` is done on day `i`.
- **Transition:** `dp[i][a] = points[i][a] + max(dp[i-1][b])` over `b ≠ a`.
- **Base case:** `dp[0][a] = points[0][a]`.
- **Fill order:** `i = 1 … n-1`, all 3 activities per day. Answer `max(dp[n-1][*])`.

**Recursion → memo → tabulation → O(1) space**
1. Recursion `f(day, last)` = best for days `0..day` when activity `last` is banned on `day`
   (`last = 3` means nothing is banned); memoize on `(day, last)`, n × 4 states.
2. Tabulate the `dp[i][a]` table above.
3. Only the previous day is needed → keep 3 numbers.

## Dry Run

`points = [[10,40,70],[20,50,80],[30,60,90]]`:

| day | dp[i][0] | dp[i][1] | dp[i][2] |
|-----|----------|----------|----------|
| 0 | 10 | 40 | 70 |
| 1 | 20 + max(40,70) = 90 | 50 + max(10,70) = 120 | 80 + max(10,40) = 120 |
| 2 | 30 + max(120,120) = 150 | 60 + max(90,120) = 180 | 90 + max(90,120) = **210** |

Answer `max(150, 180, 210) = 210`.

## Complexity

- **Time:** O(n · 3 · 3) = O(n).
- **Space:** O(n · 3), or O(1) with a rolling array of 3.

## Edge Cases

- `n = 1` → the max of the first row.
- All activities equal on every day → any alternating schedule, `n · value`.
- `k` activities instead of 3 → O(n · k²), or O(n · k) by tracking the best and second-best of the previous row.

## Tips & Tricks

- "Can't pick the same thing twice in a row" → add **the last choice** to the DP state.
- Same family: Paint House (LeetCode 256), House Robber with colours, Paint Fence.
- Write the 2D table first; the rolling 3-value version is an easy upgrade.
- Common bug: letting `b == a` slip into the inner max.

## Interview Follow-ups

- Paint House II (k colours): best + second-best trick for O(n · k).
- Can't repeat an activity within **2** days: state becomes (day, last two activities).
- Print the schedule: backtrack the argmax per day.
