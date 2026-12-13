---
title: "Jump Game"
number: 218
slug: 218-jump-game
level: Advanced
related: dsa/16-greedy/problems/02-jump-game
difficulty: Medium
patterns: [1d-dp, greedy]
link: https://leetcode.com/problems/jump-game/
---

> 📖 Full deep-dive with more approaches: [Jump Game](../../../dsa/16-greedy/problems/02-jump-game/)

## Problem

You start at index 0 of an array `nums`, where `nums[i]` is the **maximum** jump length from
index `i` (you may jump any length from 1 to `nums[i]`). Return `true` if you can reach the last
index.

- **Input:** `nums[]` (non-negative)
- **Output:** `true` / `false`

## Example

```text
Input:  nums = [2, 3, 1, 1, 4]
Output: true     (0 → 1 → 4)

Input:  nums = [3, 2, 1, 0, 4]
Output: false    (every path gets stuck on index 3, whose value is 0)
```

## Approach

**DP view:** index `i` is "good" if one of the indices it can jump to is good. The last index is
good by definition. Evaluate from right to left, so all targets are known when we reach `i`.

**Greedy view (optimal):** reachable indices always form a prefix `[0, far]`. Scan left to
right, extend `far = max(far, i + nums[i])`, and fail if `i > far`.

**Brute force:** try every jump recursively, exponential.

**DP formulation**
- **State:** `good[i]` = true if the last index is reachable from `i`.
- **Transition:** `good[i] = OR of good[j]` for `j in [i+1, min(n-1, i+nums[i])]`.
- **Base case:** `good[n-1] = true`.
- **Fill order:** `i = n-2` **down to** 0. Answer `good[0]`.

**Recursion → memo → tabulation → greedy**
1. Memo `f(i)` with the transition above (O(n²) worst case).
2. Tabulate right to left.
3. Notice you only need the **leftmost good index**: keep `lastGood`, and `i` is good iff
   `i + nums[i] ≥ lastGood`. That's the O(n), O(1) greedy.

## Dry Run

| i | nums[i] | good[i] for [2,3,1,1,4] | good[i] for [3,2,1,0,4] |
|---|---------|-------------------------|-------------------------|
| 4 | 4 / 4 | T (end) | T (end) |
| 3 | 1 / 0 | T (→4) | F (can't move) |
| 2 | 1 / 1 | T (→3) | F (→3 only) |
| 1 | 3 / 2 | T | F (→2,3) |
| 0 | 2 / 3 | **T** | **F** (→1,2,3) |

## Complexity

- **Time:** O(n²) DP/memo (each i scans its jump range); O(n) greedy.
- **Space:** O(n) DP; O(1) greedy.

## Edge Cases

- Single element → true (already at the end).
- `nums[0] = 0` and `n > 1` → false.
- Zeros are only a problem if you can't jump **over** them.

## Tips & Tricks

- "Can I reach the end?" → greedy farthest reach; "how many ways / min cost?" → DP.
- Right-to-left DP → "last good index" → greedy: a nice story to tell in interviews.
- The DP is a good warm-up for #219 (minimum jumps), where `OR` becomes `min`.
- Mistake: stopping the greedy loop at `far` instead of checking `i > far` for every i.

## Interview Follow-ups

- Minimum number of jumps (#219, LeetCode 45).
- Jump Game III: jump `i ± nums[i]`, reach any zero → BFS/DFS.
- Jump Game VII / with cost: sliding-window DP or deque.
