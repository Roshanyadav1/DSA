---
title: "Maximum profit from stock prices"
number: 40
slug: 040-maximum-profit-from-stock-prices
level: Advanced
related: dsa/01-arrays/problems/03-best-time-to-buy-sell-stock
difficulty: Easy
patterns: [greedy, running-min]
link: https://leetcode.com/problems/best-time-to-buy-and-sell-stock/
---

> 📖 Full deep-dive with more approaches: [Best Time to Buy and Sell Stock](../../../dsa/01-arrays/problems/03-best-time-to-buy-sell-stock/)

## Problem

`prices[i]` is a stock's price on day `i`. Buy on one day and sell on a **later** day (one
transaction). Return the maximum profit, or `0` if no profitable trade exists.

## Example

```text
Input:  prices = [7, 1, 5, 3, 6, 4]
Output: 5            (buy at 1, sell at 6)

Input:  prices = [7, 6, 4, 3, 1]
Output: 0
```

## Approach

**Brute force:** try every buy/sell pair `i < j`, O(n²).

**Intuition:** if you sell on day `j`, the best buy is the **cheapest price before `j`**. So sweep once,
keeping the minimum price seen so far, and at each day ask "what if I sold today?".

1. `minSoFar = prices[0]`, `best = 0`.
2. For each later price `p`: `best = max(best, p − minSoFar)`, then `minSoFar = min(minSoFar, p)`.
3. Return `best`.

## Dry Run

| day | price | minSoFar (before) | p − min | best |
|-----|-------|-------------------|---------|------|
| 1 | 1 | 7 | -6 | 0 |
| 2 | 5 | 1 | 4 | 4 |
| 3 | 3 | 1 | 2 | 4 |
| 4 | 6 | 1 | 5 | 5 |
| 5 | 4 | 1 | 3 | 5 |

## Complexity

- **Time:** O(n), single pass.
- **Space:** O(1).

## Edge Cases

- Prices only fall: answer `0` (don't trade).
- One day (or empty): `0`.
- The minimum is on the last day: it can't be used as a buy, and the order of updates handles that.

## Tips & Tricks

- "Best pair `i < j` maximising `a[j] − a[i]`" → **running minimum**.
- It's Kadane in disguise: max subarray sum of daily differences.
- Common mistake: using the global min/max; the min must come **before** the max.
- Start `best` at 0, not `INT_MIN`; not trading is allowed.

## Interview Follow-ups

- Unlimited transactions (LC 122): add every positive daily difference.
- At most 2 or k transactions (LC 123 / 188): DP with states.
- With cooldown or transaction fee (LC 309 / 714): state-machine DP.
