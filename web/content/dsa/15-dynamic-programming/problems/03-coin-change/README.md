---
title: Coin Change
slug: coin-change
difficulty: Medium
order: 3
patterns: [dynamic-programming, unbounded-knapsack, 1d-dp]
companies: [Amazon, Google, Goldman Sachs, Microsoft, Uber]
leetcode: https://leetcode.com/problems/coin-change/
visualizer: coin-change
---

## Problem

You have coin denominations `coins[]` with an **unlimited supply** of each, and a target
`amount`. Return the **fewest number of coins** that add up exactly to `amount`. If it is
impossible, return `-1`. (`amount = 0` needs 0 coins.)

## Examples

```text
Input:  coins = [1, 2, 5], amount = 11
Output: 3
Explanation: 11 = 5 + 5 + 1
```

```text
Input:  coins = [2], amount = 3
Output: -1
Explanation: Only even sums are reachable with 2s.
```

```text
Input:  coins = [1, 3, 4], amount = 6
Output: 2
Explanation: 3 + 3. Greedy (largest first) would take 4 + 1 + 1 = 3 coins — wrong!
```

## Constraints

- `1 <= coins.length <= 12`
- `1 <= coins[i] <= 2^31 - 1`
- `0 <= amount <= 10^4`

## Intuition

Think about the **last coin** you add. If the last coin is `c`, the rest must form `amount - c`
using the fewest coins. We don't know which coin is last, so try all of them:

```
minCoins(a) = 1 + min over c in coins (c <= a) of minCoins(a - c)
```

"Fewest / minimum" + "unlimited copies" + "exact target" → **unbounded knapsack** DP. The
third example proves greedy is wrong, so we must explore every choice — and `minCoins(a)` for
small `a` is needed again and again.

| Step | Answer |
|---|---|
| State | `dp[a]` = min coins to make amount `a` exactly (`INF` if impossible) |
| Transition | `dp[a] = min(dp[a], dp[a - c] + 1)` for every coin `c <= a` |
| Base case | `dp[0] = 0` |
| Order | `a = 1 .. amount` (each `dp[a]` uses smaller amounts) |
| Answer | `dp[amount]`, or `-1` if still `INF` |

## Approach 1: Brute Force

**Recursion** trying every coin as the last coin:

```cpp
int solve(int a, vector<int>& coins) {
    if (a == 0) return 0;                       // nothing left -> 0 coins
    if (a < 0)  return INF;                     // overshoot -> impossible
    int best = INF;
    for (int c : coins) best = min(best, solve(a - c, coins) + 1);
    return best;
}
```

Branching factor `k` (number of coins), depth up to `amount` → `O(k^amount)` time. For
`amount = 11, coins = [1,2,5]` the call `solve(6)` is reached via 5+…, 2+2+2+…, 1+…+1 etc.

## Approach 2: Optimal

### 2a. Memoization

1. `memo[a] = -2` means "not computed" (we use `-1` as the "impossible" answer).
2. `solve(a)`: `a == 0 → 0`; `a < 0 → -1`; cached → return.
3. For each coin, `sub = solve(a - c)`; if `sub != -1`, `best = min(best, sub + 1)`.
4. Store `best` (or `-1`), return. Time `O(amount × k)`, space `O(amount)`.

### 2b. Tabulation

1. `dp` of size `amount + 1`, filled with `INF = amount + 1` (more coins than ever possible).
2. `dp[0] = 0`.
3. For `a = 1..amount`, for each coin `c <= a`: `dp[a] = min(dp[a], dp[a - c] + 1)`.
4. Return `dp[amount] > amount ? -1 : dp[amount]`.

Already 1D — no further space optimisation needed. (Loop order can also be coins-outer,
amount-inner going **upward**; going upward is what allows reusing a coin.)

## Dry Run

`coins = [1, 2, 5]`, `amount = 11`. `INF` shown as ∞.

| a | via 1: dp[a-1]+1 | via 2: dp[a-2]+1 | via 5: dp[a-5]+1 | dp[a] |
|---|---|---|---|---|
| 0 | – | – | – | 0 |
| 1 | 0+1 = 1 | – | – | 1 |
| 2 | 1+1 = 2 | 0+1 = 1 | – | 1 |
| 3 | 1+1 = 2 | 1+1 = 2 | – | 2 |
| 4 | 2+1 = 3 | 1+1 = 2 | – | 2 |
| 5 | 2+1 = 3 | 2+1 = 3 | 0+1 = 1 | 1 |
| 6 | 1+1 = 2 | 2+1 = 3 | 1+1 = 2 | 2 |
| 7 | 2+1 = 3 | 1+1 = 2 | 1+1 = 2 | 2 |
| 8 | 2+1 = 3 | 2+1 = 3 | 2+1 = 3 | 3 |
| 9 | 3+1 = 4 | 2+1 = 3 | 2+1 = 3 | 3 |
| 10 | 3+1 = 4 | 3+1 = 4 | 1+1 = 2 | 2 |
| 11 | 2+1 = 3 | 3+1 = 4 | 2+1 = 3 | **3** |

Final table: `[0, 1, 1, 2, 2, 1, 2, 2, 3, 3, 2, 3]` → answer **3** (5 + 5 + 1).

## Complexity

| Version | Time | Space |
|---|---|---|
| Recursion | O(k^amount) | O(amount) stack |
| Memoization | O(amount × k) | O(amount) memo + stack |
| Tabulation | O(amount × k) | O(amount) |

`amount + 1` states × `k` coins tried per state.

## Edge Cases

- `amount = 0` → 0 (no coins needed).
- Impossible target (`coins = [2], amount = 3`) → `-1`.
- Coins larger than `amount` are simply never used (`c <= a` check). Coins up to `2^31 - 1`
  means `a - c` must be checked before subtracting to avoid weird negatives — the `c <= a`
  guard handles it.
- Use `INF = amount + 1` instead of `INT_MAX` so `dp[a - c] + 1` can never overflow.

## Follow-ups & Interview Tips

- **Count the number of combinations (Coin Change II):** `dp[a] += dp[a - c]`, with **coins in
  the outer loop** so `1+2` and `2+1` count once. Amount-outer would count permutations.
- **Each coin at most once?** That is 0/1 knapsack — loop amount **downward**.
- **Return the coins used:** store `parent[a] = c` when `dp[a]` improves, then walk back from `amount`.
- BFS also works: amounts are nodes, coins are edges, shortest path = fewest coins.
- Always mention greedy fails for non-canonical coin systems, with `[1,3,4], 6`.

## Related Problems

- [Coin Change II](https://leetcode.com/problems/coin-change-ii/)
- [Perfect Squares](https://leetcode.com/problems/perfect-squares/)
- [Minimum Cost For Tickets](https://leetcode.com/problems/minimum-cost-for-tickets/)
- [Combination Sum IV](https://leetcode.com/problems/combination-sum-iv/)
- [0/1 Knapsack](../05-zero-one-knapsack/)
