---
title: "Gas Station Problem"
number: 236
slug: 236-gas-station-problem
level: Greedy & Scheduling
related: dsa/16-greedy/problems/04-gas-station
difficulty: Medium
patterns: [greedy, prefix-sum]
link: https://leetcode.com/problems/gas-station/
---

> 📖 Full deep-dive with more approaches: [Gas Station](../../../dsa/16-greedy/problems/04-gas-station/)

## Problem

`n` gas stations sit on a circular route. Station `i` gives `gas[i]` fuel, and driving from `i` to `i+1` costs `cost[i]`. You start with an empty tank of unlimited capacity. Return the index of the start station from which you can complete one full clockwise loop, or `-1` if no such station exists. If an answer exists, it is unique.

## Example

```text
Input:  gas = [1,2,3,4,5], cost = [3,4,5,1,2]
Output: 3
Explanation: start at 3: tank 4-1=3 → 3+5-2=6 → 6+1-3=4 → 4+2-4=2 → 2+3-5=0 ✓
```

```text
Input:  gas = [2,3,4], cost = [3,4,3]
Output: -1     (total gas 9 < total cost 10)
```

## Approach

**Intuition:** Two facts make this a single pass.
1. If `Σgas < Σcost`, no start works. Otherwise some start **does** work.
2. If you start at `s` and run dry while reaching `i+1`, then **no station between s and i** can be the start either. Each of them would arrive at `i+1` with even less fuel, because they skip the non-negative surplus collected from `s` onward. So jump the candidate to `i + 1` and reset the tank.

Brute force: simulate from every start, at O(n²).

1. `total = 0`, `tank = 0`, `start = 0`.
2. For each `i`: `diff = gas[i] − cost[i]`, then `total += diff` and `tank += diff`.
3. If `tank < 0`, set `start = i + 1` and `tank = 0`.
4. Return `total >= 0 ? start : -1`.

## Dry Run

`diff = gas − cost = [-2,-2,-2,3,3]`

| i | diff | tank | start | total |
|---|------|------|-------|-------|
| 0 | -2 | -2 → reset 0 | 1 | -2 |
| 1 | -2 | -2 → reset 0 | 2 | -4 |
| 2 | -2 | -2 → reset 0 | 3 | -6 |
| 3 | 3 | 3 | 3 | -3 |
| 4 | 3 | 6 | 3 | 0 |

`total = 0 ≥ 0`, so the answer is **3**.

## Complexity

- **Time:** O(n), because it is a single pass.
- **Space:** O(1), using only three counters.

## Edge Cases

- `n = 1`: the answer is `0` if `gas[0] >= cost[0]`, else `-1`.
- `total == 0` exactly is still feasible (you arrive with 0 fuel).
- `start` can become `n` only when `total < 0`, and then we return `-1` anyway.
- All differences are zero: start at 0.

## Tips & Tricks

- "Circular route with gains and losses, find a start" means **total check plus reset on negative**.
- Remember: "if I can't reach `i+1` from `s`, nobody in between can either".
- It is the same structure as Kadane's reset (drop the prefix when it goes negative).
- Common mistake: also checking `tank >= 0` at the end instead of `total >= 0`. The total is what proves feasibility.

## Interview Follow-ups

- Return **all** valid starts when uniqueness is not guaranteed (use the prefix-sum minimum trick).
- The tank has limited capacity, which breaks the greedy and needs simulation or a monotonic deque.
- Minimum number of refuelling stops (LeetCode 871, uses a max-heap).
- Counter-clockwise travel allowed too.
