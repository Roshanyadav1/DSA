---
title: "Egg Dropping Puzzle"
number: 214
slug: 214-egg-dropping-puzzle
level: Intermediate
difficulty: Hard
patterns: [2d-dp, minimax-dp]
link: https://www.geeksforgeeks.org/problems/egg-dropping-puzzle-1587115620/1
---

## Problem

You have `k` identical eggs and a building with `n` floors. There is a critical floor `f`
(0 ≤ f ≤ n): an egg dropped from above `f` breaks, from `f` or below it survives. A broken egg
can't be reused. Return the **minimum number of drops needed in the worst case** to find `f`
for certain.

- **Input:** `k` eggs, `n` floors
- **Output:** minimum worst-case number of attempts

## Example

```text
Input:  k = 2, n = 10
Output: 4

Input:  k = 1, n = 2
Output: 2        (with one egg you must try floor 1, then floor 2)
```

## Approach

Suppose we drop from floor `x`. Two outcomes:
- it **breaks** → `f` is below `x`: solve `k-1` eggs, `x-1` floors;
- it **survives** → `f` is above: solve `k` eggs, `n-x` floors.

The adversary picks the worse outcome (`max`), and we pick the best floor (`min`):
a **min-max DP**.

**Brute force:** that recursion without caching, exponential.

**DP formulation (classic)**
- **State:** `dp[e][f]` = min worst-case drops with `e` eggs and `f` floors.
- **Transition:** `dp[e][f] = 1 + min over x in [1, f] of max(dp[e-1][x-1], dp[e][f-x])`.
- **Base case:** `dp[e][0] = 0`, `dp[e][1] = 1`, `dp[1][f] = f` (linear scan).
- **Fill order:** `e = 2 … k`, `f = 2 … n`. O(k · n²).

**Optimised view ("how many floors can m moves cover?")**
- `cover[m][e] = cover[m-1][e-1] + cover[m-1][e] + 1` (floors below if it breaks + floors
  above if it survives + the floor we dropped from). Smallest `m` with `cover[m][k] ≥ n` is the
  answer, O(k · answer) time.

**Recursion → memo → tabulation**: memoize `f(e, floors)`, tabulate `dp[e][f]`, then use the
`cover` formulation when `n` is large.

## Dry Run

Classic table, `k = 2` (rows = eggs, columns = floors):

| eggs \ floors | 1 | 2 | 3 | 4 | 5 | 6 |
|---------------|---|---|---|---|---|---|
| 1 | 1 | 2 | 3 | 4 | 5 | 6 |
| 2 | 1 | 2 | 2 | 3 | 3 | 3 |

`cover[m][2]` for `n = 10`: m=1 → 1, m=2 → 3, m=3 → 6, m=4 → **10 ≥ 10** → answer 4.

## Complexity

- **Time:** O(k · n²) classic; O(k · n log n) with binary search on `x`; O(k · answer) with `cover`.
- **Space:** O(k · n) classic; O(k) for the `cover` version (one row per move).

## Edge Cases

- `n = 0` → 0; `n = 1` → 1.
- `k = 1` → `n` (no choice but a linear scan).
- `k ≥ log₂(n+1)` → binary search is possible: answer `⌈log₂(n+1)⌉`.

## Tips & Tricks

- "Minimise the worst case" → `min over choices of max over outcomes`.
- Remember the two subproblems: **breaks → (e-1, x-1)**, **survives → (e, f-x)**.
- When n is huge (10⁴+), switch the state to "moves" (`cover`): this is LeetCode 887's intended solution.
- Common mistake: forgetting the `+1` for the current drop.

## Interview Follow-ups

- Super Egg Drop (LeetCode 887): n up to 10⁴ → binary search on `x` or the `cover` DP.
- Two eggs, 100 floors (LeetCode 1884): closed form, smallest `m` with `m(m+1)/2 ≥ n` → 14.
- Return the actual dropping strategy (store the best `x`).
