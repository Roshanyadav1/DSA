---
title: "Minimum number of jumps to reach end"
number: 39
slug: 039-minimum-number-of-jumps-to-reach-end
level: Advanced
difficulty: Medium
patterns: [greedy, bfs-levels]
link: https://leetcode.com/problems/jump-game-ii/
---

## Problem

Each `arr[i]` is the **maximum** number of steps you can jump forward from index `i`. Starting at
index 0, return the minimum number of jumps to reach the last index, or `-1` if it is unreachable.
(LeetCode 45 guarantees reachability; the GFG version asks for `-1`.)

## Example

```text
Input:  arr = [2, 3, 1, 1, 4]
Output: 2            (0 -> 1 -> 4)

Input:  arr = [1, 0, 3]
Output: -1           (stuck at index 1)
```

## Approach

**Brute force / DP:** `dp[i] = 1 + min(dp[j])` over all `j` that can reach `i`, O(n²).

**Intuition:** think of it as **BFS by levels** without a queue. With `jumps` jumps you can reach any
index up to `curEnd`. While walking through that level, track `farthest`, the furthest index reachable
with one more jump. When you finish the level (`i == curEnd`), you must jump: `jumps++` and the next
level ends at `farthest`. If `farthest` doesn't move past `i`, you're stuck.

1. `jumps = 0`, `curEnd = 0`, `farthest = 0`. If `n == 1`, return 0.
2. For `i = 0 .. n − 2`:
   1. `farthest = max(farthest, i + arr[i])`.
   2. If `i == curEnd`: if `farthest <= i` return `-1`; else `jumps++`, `curEnd = farthest`;
      stop early if `curEnd >= n − 1`.
3. Return `jumps`.

## Dry Run

`arr = [2, 3, 1, 1, 4]`, `n = 5`

| i | arr[i] | farthest | i == curEnd? | jumps | curEnd |
|---|--------|----------|--------------|-------|--------|
| 0 | 2 | 2 | yes | 1 | 2 |
| 1 | 3 | 4 | no | 1 | 2 |
| 2 | 1 | 4 | yes | 2 | 4 → reaches end |

Answer **2**.

## Complexity

- **Time:** O(n), one pass over the array.
- **Space:** O(1).

## Edge Cases

- `n == 1`: already at the end, 0 jumps (even if `arr[0] == 0`).
- `arr[0] == 0` with `n > 1`: unreachable → `-1`.
- A zero you can jump **over** is fine; only a level that can't extend is fatal.
- Jumps that overshoot the end: still count as reaching it.

## Tips & Tricks

- "Minimum jumps" + "max jump length" → **greedy level BFS** (`curEnd`, `farthest`).
- Loop only to `n − 2`: you never need to jump *from* the last index.
- The jump happens when you **finish** a level, not when you find a better spot.
- Common mistake: greedily taking the biggest jump from each index; that is not optimal.
- Related: Jump Game I (LC 55) only asks *whether* you can reach; track `farthest` alone.

## Interview Follow-ups

- Return the actual path of indices.
- Jump Game III (LC 1306): jump `±arr[i]`, reach any zero (BFS/DFS).
- Jump Game VI (LC 1696): maximise score with window `k` (DP + monotonic deque).
- Weighted jumps / costs → Dijkstra or DP.
