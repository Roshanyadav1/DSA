---
title: Greedy – Tips & Tricks
type: tips
---

## Tips & Tricks

1. **Greedy = a locally best choice that never needs undoing.** Before coding, try to break your greedy rule with a counter-example.
2. **Intervals: sort by END.** To keep the most non-overlapping intervals, always pick the one that ends earliest.
3. **Jump game.** Track the farthest index you can reach. If `i > farthest`, you're stuck.
4. **Gas station.** If the total gas is at least the total cost, an answer exists. Restart the start point whenever the running tank goes negative.
5. **Match the smallest that fits.** For assign cookies, sort both arrays and give each child the smallest cookie that satisfies them.
6. **Prove it (briefly).** Exchange argument: swapping the greedy choice into any optimal solution doesn't make it worse.
7. **When greedy fails.** Coin change with arbitrary coins and 0/1 knapsack need DP, not greedy.

> 💡 See also: [General problem-solving tips](../../guides/TIPS_AND_TRICKS.md)
