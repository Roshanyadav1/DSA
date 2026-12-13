---
title: Jump Game
slug: jump-game
difficulty: Medium
order: 2
patterns: [greedy, array, farthest-reach]
companies: [Amazon, Microsoft, Google, Meta, Apple]
leetcode: https://leetcode.com/problems/jump-game/
---

## Problem

You start at index 0 of `nums`. `nums[i]` is the **maximum** jump length from index `i` (you may
jump any distance from 0 to `nums[i]`). Return `true` if you can reach the **last index**,
otherwise `false`.

## Examples

```text
Input:  nums = [2, 3, 1, 1, 4]
Output: true
Explanation: 0 → 1 (jump 1), then 1 → 4 (jump 3).
```

```text
Input:  nums = [3, 2, 1, 0, 4]
Output: false
Explanation: Every path lands on index 3, whose value is 0 — a dead end before index 4.
```

```text
Input:  nums = [0]
Output: true
Explanation: Already at the last index.
```

## Constraints

- `1 <= nums.length <= 10^4`
- `0 <= nums[i] <= 10^5`

## Intuition

"Can you reach …" with **maximum** jump lengths: you never need to know *which* path you took,
only **how far you could possibly get**.

Key fact: the set of reachable indices is always a **prefix** `[0, far]`. If you can stand on
index `i`, you can reach every index up to `i + nums[i]`. So walk left to right, keep `far =
max(far, i + nums[i])`, and if you ever stand at an index `i > far`, you're stuck.

The only way to fail is a "wall" of zeros you can't jump over — and `far` detects exactly that.

## Approach 1: Brute Force

**Recursion / DP**: `canReach(i) = true` if `i == n-1`, else any `canReach(i + k)` for
`1 <= k <= nums[i]`.

- Plain recursion: exponential.
- Memoised / bottom-up DP (`good[i]` computed right to left): `O(n · max(nums))` → up to
  `10^4 × 10^5` = 1e9 in the worst case — too slow.

## Approach 2: Optimal

1. `far = 0` (farthest index reachable so far).
2. For `i = 0 .. n-1`:
   - If `i > far` → index `i` is unreachable → return `false`.
   - `far = max(far, i + nums[i])`.
   - If `far >= n - 1` → return `true` early.
3. Return `true`.

(Equivalent backward greedy: `goal = n-1`; for `i` from `n-2` down to 0, if `i + nums[i] >=
goal` then `goal = i`; answer `goal == 0`.)

## Dry Run

Example 1: `nums = [2, 3, 1, 1, 4]`, `n - 1 = 4`

| i | nums[i] | i > far? | i + nums[i] | far after | far ≥ 4? |
|---|---|---|---|---|---|
| 0 | 2 | 0 > 0 no | 2 | 2 | no |
| 1 | 3 | 1 > 2 no | 4 | 4 | **yes → true** |

Example 2: `nums = [3, 2, 1, 0, 4]`

| i | nums[i] | i > far? | i + nums[i] | far after |
|---|---|---|---|---|
| 0 | 3 | no | 3 | 3 |
| 1 | 2 | no | 3 | 3 |
| 2 | 1 | no | 3 | 3 |
| 3 | 0 | no | 3 | 3 |
| 4 | 4 | **4 > 3 yes → false** | – | – |

## Complexity

- **Time:** `O(n)` — one pass.
- **Space:** `O(1)` — one integer.

## Edge Cases

- Single element → `true` (already at the end).
- `nums[0] = 0` and `n > 1` → `false`.
- Zeros that can be jumped over (`[2, 0, 0]` → true; `[1, 0, 1]` → false).
- Large jumps (`i + nums[i]` up to ~1.1e5) fit in `int`.

## Follow-ups & Interview Tips

- **Jump Game II (min jumps):** BFS by levels — `curEnd`, `far`; when `i == curEnd`, `jumps++`,
  `curEnd = far`. Still `O(n)`.
- **Jump Game III** (jump exactly `±arr[i]`): graph BFS/DFS.
- **Jump Game VII / with costs:** sliding window / deque DP.
- Mention the DP solution first if you want, then say "but reachable indices form a prefix, so one
  variable is enough" — that insight is what the interviewer is looking for.

## Related Problems

- [Jump Game II](https://leetcode.com/problems/jump-game-ii/)
- [Jump Game III](https://leetcode.com/problems/jump-game-iii/)
- [Video Stitching](https://leetcode.com/problems/video-stitching/)
- [Minimum Number of Taps to Open to Water a Garden](https://leetcode.com/problems/minimum-number-of-taps-to-open-to-water-a-garden/)
