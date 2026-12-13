---
title: Best Time to Buy and Sell Stock
slug: best-time-to-buy-sell-stock
difficulty: Easy
order: 3
patterns: [array, running-min, greedy]
companies: [Amazon, Meta, Bloomberg, Microsoft, Goldman Sachs]
leetcode: https://leetcode.com/problems/best-time-to-buy-and-sell-stock/
---

## Problem

`prices[i]` is a stock's price on day `i`. Choose **one** day to buy and a **later** day to sell to
maximise profit. Return the maximum profit, or `0` if no profitable trade exists.

## Examples

```text
Input:  prices = [7, 1, 5, 3, 6, 4]
Output: 5
Explanation: buy on day 1 (price 1), sell on day 4 (price 6): 6 - 1 = 5.
Selling on day 0 is not allowed after buying on day 1.
```

```text
Input:  prices = [7, 6, 4, 3, 1]
Output: 0
Explanation: prices only fall; don't trade.
```

```text
Input:  prices = [2, 4, 1]
Output: 2
Explanation: buy at 2, sell at 4. The later 1 is cheaper but nothing comes after it.
```

## Constraints

- `1 ≤ prices.length ≤ 10⁵`
- `0 ≤ prices[i] ≤ 10⁴`

## Intuition

We want `max(prices[j] − prices[i])` with `i < j`. Fix the **sell** day `j`: the best buy day is
simply the **cheapest price before j**. So while scanning left to right keep `minSoFar`; each day
compute "profit if I sell today" = `price − minSoFar`.

```
 price
   7 |*
   6 |                 *         <- sell here (6 - 1 = 5)
   5 |         *
   4 |                      *
   3 |              *
   1 |    *                       <- minSoFar
     +---------------------------- day
       0    1    2    3    4    5
```

## Approach 1: Brute Force

Try every pair `i < j`, track max `prices[j] − prices[i]`. O(n²) → 5·10⁹ at `n = 10⁵`, too slow.

## Approach 2: Optimal

1. `minSoFar = prices[0]`, `best = 0`.
2. For each price `p` from day 1:
   1. `best = max(best, p − minSoFar)` (sell today).
   2. `minSoFar = min(minSoFar, p)` (today might be the best buy day for the future).
3. Return `best`.

The order inside the loop doesn't actually matter here (selling the same day gives 0), but
"sell, then update min" matches the `i < j` requirement most naturally.

## Dry Run

`prices = [7, 1, 5, 3, 6, 4]`

| day | price | minSoFar (before) | profit today | best | minSoFar (after) |
|---|---|---|---|---|---|
| 0 | 7 | — | — | 0 | 7 |
| 1 | 1 | 7 | -6 | 0 | 1 |
| 2 | 5 | 1 | 4 | 4 | 1 |
| 3 | 3 | 1 | 2 | 4 | 1 |
| 4 | 6 | 1 | 5 | **5** | 1 |
| 5 | 4 | 1 | 3 | 5 | 1 |

## Complexity

- **Time:** O(n) — single pass.
- **Space:** O(1).

## Edge Cases

- Single day → profit 0.
- Strictly decreasing prices → 0 (never negative because `best` starts at 0).
- Minimum appears at the very end → ignored correctly because nothing comes after it.

## Follow-ups & Interview Tips

- It is Kadane in disguise: on the daily differences `prices[i] − prices[i−1]`, the answer is the
  maximum subarray sum (floored at 0).
- **Stock II** (unlimited transactions) → sum every positive daily difference.
- **Stock III / IV** (at most 2 / k transactions) and **with cooldown / fee** → state-machine DP.
- Say "for each sell day, the best buy day is the min to its left" — that sentence *is* the solution.

## Related Problems

- [Best Time to Buy and Sell Stock II](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-ii/)
- [Best Time to Buy and Sell Stock III](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iii/)
- [Maximum Subarray](../04-maximum-subarray/)
- [Maximum Difference Between Increasing Elements](https://leetcode.com/problems/maximum-difference-between-increasing-elements/)
