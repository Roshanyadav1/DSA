---
title: Gas Station
slug: gas-station
difficulty: Medium
order: 4
patterns: [greedy, array, prefix-sum]
companies: [Amazon, Google, Bloomberg, Microsoft, Uber]
leetcode: https://leetcode.com/problems/gas-station/
---

## Problem

`n` gas stations sit on a **circular** route. Station `i` gives `gas[i]` fuel, and driving from
station `i` to `i+1` costs `cost[i]` fuel. Your tank is unlimited but starts **empty**. Return
the starting station index from which you can travel around the whole circle once clockwise, or
`-1` if impossible. If a solution exists it is guaranteed to be **unique**.

## Examples

```text
Input:  gas = [1, 2, 3, 4, 5], cost = [3, 4, 5, 1, 2]
Output: 3
Explanation: Start at 3: tank 4-1=3 → +5-2=6 → +1-3=4 → +2-4=2 → +3-5=0. Back at 3. ✓
```

```text
Input:  gas = [2, 3, 4], cost = [3, 4, 3]
Output: -1
Explanation: Total gas 9 < total cost 10 — no start can work.
```

```text
Input:  gas = [5], cost = [4]
Output: 0
Explanation: Single station with enough gas for the loop.
```

## Constraints

- `n == gas.length == cost.length`
- `1 <= n <= 10^5`
- `0 <= gas[i], cost[i] <= 10^4`

## Intuition

Let `gain[i] = gas[i] - cost[i]` (net fuel change when leaving station `i`).

**Fact 1 — feasibility:** if `sum(gain) < 0`, no start works (you burn more than you collect).
If `sum(gain) >= 0`, some start works (a classic result: start just after the point where the
running prefix sum is lowest).

**Fact 2 — skipping:** start at `s`, drive, and suppose the tank first goes negative after
station `i`. Then **no station between `s` and `i` can be the start either**: you arrived at each
such station `k` with tank ≥ 0, and starting fresh at `k` means arriving with 0 — never better.
So jump the candidate start to `i + 1` and reset the tank.

One pass, two running sums: `total` (feasibility) and `tank` (current candidate).

## Approach 1: Brute Force

Try every start `s`; simulate `n` steps around the circle; return the first `s` whose tank never
drops below zero.

- Time: `O(n²)` → `10^10` for `n = 10^5` → TLE.
- Space: `O(1)`.

## Approach 2: Optimal

1. `total = 0`, `tank = 0`, `start = 0`.
2. For `i = 0..n-1`:
   - `gain = gas[i] - cost[i]`; `total += gain`; `tank += gain`.
   - If `tank < 0` → none of `start..i` works: `start = i + 1`, `tank = 0`.
3. Return `total >= 0 ? start : -1`.

(No need to wrap around and re-check: if `total >= 0`, the stretch from `start` to the end has
non-negative fuel, and the deficit before `start` is covered by the overall surplus.)

## Dry Run

Example 1: `gas = [1,2,3,4,5]`, `cost = [3,4,5,1,2]`

| i | gas | cost | gain | total | tank (before reset) | tank < 0? | start | tank after |
|---|---|---|---|---|---|---|---|---|
| 0 | 1 | 3 | −2 | −2 | −2 | yes | 1 | 0 |
| 1 | 2 | 4 | −2 | −4 | −2 | yes | 2 | 0 |
| 2 | 3 | 5 | −2 | −6 | −2 | yes | 3 | 0 |
| 3 | 4 | 1 | +3 | −3 | 3 | no | 3 | 3 |
| 4 | 5 | 2 | +3 | 0 | 6 | no | 3 | 6 |

`total = 0 >= 0` → answer **3**.

Example 2: gains `[-1, -1, 1]` → `total = -1 < 0` → **-1**.

## Complexity

- **Time:** `O(n)` — single pass.
- **Space:** `O(1)`.

## Edge Cases

- `n = 1` → `0` if `gas[0] >= cost[0]`, else `-1`.
- `total == 0` exactly → still feasible (tank ends at exactly 0).
- All gains zero → start 0.
- `start` can become `n` only if the last gain made tank negative — but then `total < 0`
  necessarily (the suffix after the previous reset is negative and every earlier block was negative
  too), so we return `-1` and never output `n`.

## Follow-ups & Interview Tips

- **Prove uniqueness / correctness** with the "lowest prefix sum" picture: plot running fuel; start
  right after the global minimum so the curve never dips below its starting level.
- **Return the minimum starting fuel instead?** It's `max(0, -min prefix sum)` for a given start.
- **Counter-clockwise allowed too?** Run the same algorithm on the reversed arrays.
- Interviewers usually want the skip argument ("why jump to `i+1`?") explained in words — practise it.

## Related Problems

- [Maximum Subarray (Kadane)](https://leetcode.com/problems/maximum-subarray/)
- [Circular Tour (GFG)](https://www.geeksforgeeks.org/problems/circular-tour-1587115620/1)
- [Minimum Number of Refueling Stops](https://leetcode.com/problems/minimum-number-of-refueling-stops/)
- [Maximum Sum Circular Subarray](https://leetcode.com/problems/maximum-sum-circular-subarray/)
