---
title: "Minimum Jumps to Reach End"
number: 219
slug: 219-minimum-jumps-to-reach-end
level: Advanced
related: dsa/16-greedy/problems/02-jump-game
difficulty: Medium
patterns: [1d-dp, greedy, bfs-levels]
link: https://leetcode.com/problems/jump-game-ii/
---

> 📖 Full deep-dive with more approaches: [Jump Game](../../../dsa/16-greedy/problems/02-jump-game/)

## Problem

Given `nums[]` where `nums[i]` is the maximum jump length from index `i`, return the
**minimum number of jumps** to reach the last index starting from index 0, or `-1` if it is
unreachable (GFG version; LeetCode 45 guarantees it is reachable).

- **Input:** `nums[]`
- **Output:** minimum jumps, or `-1`

## Example

```text
Input:  nums = [2, 3, 1, 1, 4]
Output: 2        (0 → 1 → 4)

Input:  nums = [1, 0, 3]
Output: -1
```

## Approach

**DP:** the fewest jumps from `i` is one jump to some reachable `j`, plus the fewest jumps from
`j`. Compute from the right end so every `j > i` is already known.

**Greedy / BFS by levels (optimal):** all indices reachable with `k` jumps form a contiguous
window. Scan it, track the farthest index the next jump can reach, and when you finish a window
increment `jumps` and move to the next window.

**Brute force:** recursion over every jump, exponential.

**DP formulation**
- **State:** `dp[i]` = min jumps from `i` to the last index.
- **Transition:** `dp[i] = 1 + min(dp[j])` for `j in [i+1, min(n-1, i+nums[i])]`.
- **Base case:** `dp[n-1] = 0`; unreachable = INF.
- **Fill order:** `i = n-2` down to 0. Answer `dp[0]` (or `-1` if INF).

**Recursion → memo → tabulation → greedy**
1. Memo `f(i)` with the transition.
2. Tabulate right to left, O(n²).
3. Greedy levels, O(n): `curEnd`, `far`, `jumps`.

## Dry Run

`nums = [2, 3, 1, 1, 4]` (DP, right to left):

| i | nums[i] | reachable j | dp[i] |
|---|---------|-------------|-------|
| 4 | 4 | (end) | 0 |
| 3 | 1 | 4 | 1 |
| 2 | 1 | 3 | 2 |
| 1 | 3 | 2, 3, 4 | 1 |
| 0 | 2 | 1, 2 | **2** |

Greedy: window `[0,0]` → far 2 → jumps 1, window `[1,2]` → far 4 → jumps 2, done.

## Complexity

- **Time:** O(n²) DP; O(n) greedy.
- **Space:** O(n) DP; O(1) greedy.

## Edge Cases

- `n = 1` → 0 jumps.
- `nums[0] = 0`, `n > 1` → -1.
- A zero inside a window that nothing can jump over → -1 (greedy: `far` stops growing at `curEnd`).

## Tips & Tricks

- "Minimum steps where each step covers a range" → BFS levels = greedy windows.
- The DP is the safe fallback in interviews; mention the O(n) greedy as the upgrade.
- Greedy loop runs to `n-2` (not `n-1`), otherwise you count an extra jump at the end.
- For unreachable detection, check `far <= i` when closing a window.

## Interview Follow-ups

- Return the actual path: store the chosen `j` per `i` in the DP.
- Jump cost per index (min cost to reach end): DP with `min(cost)`.
- Frog Jump with k steps (`|h[i] − h[j]|` cost): classic 1D DP.
- Video Stitching / Minimum Taps to Open: same greedy-window idea on intervals.
