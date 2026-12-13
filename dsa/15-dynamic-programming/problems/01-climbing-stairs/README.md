---
title: Climbing Stairs
slug: climbing-stairs
difficulty: Easy
order: 1
patterns: [dynamic-programming, 1d-dp, fibonacci]
companies: [Amazon, Adobe, Apple, Google]
leetcode: https://leetcode.com/problems/climbing-stairs/
visualizer: climbing-stairs
---

## Problem

You are at the bottom of a staircase with `n` steps. In one move you can climb either **1 step**
or **2 steps**. Return the number of **distinct ways** to reach the top (step `n`).
Two ways are different if the sequence of moves differs (`1+2` and `2+1` are different).

## Examples

```text
Input:  n = 2
Output: 2
Explanation: 1+1, 2
```

```text
Input:  n = 3
Output: 3
Explanation: 1+1+1, 1+2, 2+1
```

```text
Input:  n = 5
Output: 8
Explanation: ways(5) = ways(4) + ways(3) = 5 + 3
```

## Constraints

- `1 <= n <= 45` (answer fits in a 32-bit `int`; ways(45) = 1,836,311,903)

## Intuition

Look at the **last move**. To stand on step `n`, your final move was either:

- a 1-step from step `n-1` → every way to reach `n-1` extends to a way to reach `n`, or
- a 2-step from step `n-2` → every way to reach `n-2` extends too.

These two groups don't overlap (their last moves differ), so

```
ways(n) = ways(n-1) + ways(n-2)
```

That is exactly Fibonacci. The clue words: **"number of distinct ways"** + **small fixed set of
choices** per step → DP.

DP framework:

| Step | Answer |
|---|---|
| State | `dp[i]` = number of ways to reach step `i` from step 0 |
| Transition | `dp[i] = dp[i-1] + dp[i-2]` |
| Base case | `dp[0] = 1` (one way: do nothing), `dp[1] = 1` |
| Order | `i = 2 .. n` (increasing) |
| Answer | `dp[n]` |

## Approach 1: Brute Force

**Plain recursion** — translate the recurrence directly.

```cpp
int ways(int n) {
    if (n <= 1) return 1;              // step 0 or 1: exactly one way
    return ways(n - 1) + ways(n - 2);
}
```

Recursion tree for `n = 4` — notice `ways(2)` is solved twice and `ways(1)` three times:

```
            ways(4)
          /         \
      ways(3)      ways(2)
      /    \        /    \
  ways(2) ways(1) ways(1) ways(0)
  /    \
ways(1) ways(0)
```

- Time: `O(2^n)` — each call branches twice (more precisely `O(φ^n)`, φ ≈ 1.618).
- Space: `O(n)` recursion depth.
- For `n = 45` that is ~1.8 billion calls → TLE.

## Approach 2: Optimal

### 2a. Memoization (top-down)

1. Create `memo` of size `n+1`, filled with `-1` ("not computed").
2. In `ways(i)`: if `i <= 1` return 1.
3. If `memo[i] != -1` return it.
4. Otherwise compute `ways(i-1) + ways(i-2)`, store in `memo[i]`, return.

Every `i` from 0..n is computed once → `O(n)` time, `O(n)` space.

### 2b. Tabulation (bottom-up)

1. Allocate `dp[0..n]`, set `dp[0] = dp[1] = 1`.
2. For `i = 2..n`: `dp[i] = dp[i-1] + dp[i-2]`.
3. Return `dp[n]`.

### 2c. Space-optimised

1. `dp[i]` only needs the previous two values, so keep `prev2 = dp[i-2]`, `prev1 = dp[i-1]`.
2. Loop `i = 2..n`: `cur = prev1 + prev2; prev2 = prev1; prev1 = cur`.
3. Return `prev1`. → `O(1)` space.

## Dry Run

Tabulation for `n = 5` (Example 3), filling left to right:

| i | dp[i-2] | dp[i-1] | dp[i] = dp[i-1] + dp[i-2] | Table so far |
|---|---|---|---|---|
| 0 | – | – | 1 (base) | [1] |
| 1 | – | – | 1 (base) | [1, 1] |
| 2 | 1 | 1 | 2 | [1, 1, 2] |
| 3 | 1 | 2 | 3 | [1, 1, 2, 3] |
| 4 | 2 | 3 | 5 | [1, 1, 2, 3, 5] |
| 5 | 3 | 5 | **8** | [1, 1, 2, 3, 5, 8] |

Space-optimised version for `n = 3` (Example 2):

| i | prev2 | prev1 | cur |
|---|---|---|---|
| start | 1 | 1 | – |
| 2 | 1 → 1 | 1 → 2 | 2 |
| 3 | 1 → 2 | 2 → 3 | **3** |

## Complexity

| Version | Time | Space | Why |
|---|---|---|---|
| Recursion | O(2ⁿ) | O(n) | Two branches per call, depth n |
| Memoization | O(n) | O(n) | n+1 states, O(1) work each; memo + stack |
| Tabulation | O(n) | O(n) | One loop, one array |
| Space-optimised | O(n) | O(1) | Only two previous values kept |

## Edge Cases

- `n = 1` → 1 (loop never runs; return `prev1 = 1`).
- `n = 2` → 2.
- `n = 45` → 1,836,311,903, still fits `int` (max ≈ 2.147e9). For larger `n` use `long long` or mod.

## Follow-ups & Interview Tips

- **Steps of size 1, 2, or 3?** `dp[i] = dp[i-1] + dp[i-2] + dp[i-3]` (Tribonacci).
- **Arbitrary step set `S`?** `dp[i] = Σ dp[i - s]` for `s ∈ S, s ≤ i` — `O(n·|S|)`.
- **Some steps broken?** Set `dp[broken] = 0`.
- **n up to 10^18?** Matrix exponentiation of `[[1,1],[1,0]]` → `O(log n)`.
- **Min cost instead of count?** See Min Cost Climbing Stairs: `dp[i] = cost[i] + min(dp[i-1], dp[i-2])`.
- In the interview, explicitly say "this is Fibonacci" and walk through all four stages — it shows
  you understand the DP pipeline, not just the formula.

## Related Problems

- [Fibonacci Number](https://leetcode.com/problems/fibonacci-number/)
- [Min Cost Climbing Stairs](https://leetcode.com/problems/min-cost-climbing-stairs/)
- [N-th Tribonacci Number](https://leetcode.com/problems/n-th-tribonacci-number/)
- [Decode Ways](https://leetcode.com/problems/decode-ways/)
- [House Robber](../02-house-robber/)
