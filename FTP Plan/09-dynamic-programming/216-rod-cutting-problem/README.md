---
title: "Rod Cutting Problem"
number: 216
slug: 216-rod-cutting-problem
level: Intermediate
difficulty: Medium
patterns: [unbounded-knapsack, 1d-dp]
link: https://www.geeksforgeeks.org/problems/rod-cutting0840/1
---

## Problem

A rod of length `n` can be cut into integer-length pieces. `price[i]` is the selling price of a
piece of length `i + 1`. Return the **maximum revenue** obtainable by cutting the rod (not
cutting at all is allowed).

- **Input:** `price[]` of length `n`
- **Output:** maximum total price

## Example

```text
Input:  price = [1, 5, 8, 9, 10, 17, 17, 20]   (n = 8)
Output: 22       (pieces 2 + 6: 5 + 17)

Input:  price = [3, 5, 8, 9, 10, 17, 17, 20]
Output: 24       (eight pieces of length 1)
```

## Approach

Choose the length `c` of the **first piece**: it earns `price[c-1]`, and the remaining
`len - c` must be cut optimally too. Since any piece length can be used any number of times,
this is the **unbounded knapsack**: lengths are weights, prices are values, `n` is the capacity.

**Brute force:** try every first piece recursively, O(2ⁿ⁻¹) (each of the n−1 gaps is cut or not).

**DP formulation**
- **State:** `dp[len]` = best revenue for a rod of length `len`.
- **Transition:** `dp[len] = max over c in [1, len] of price[c-1] + dp[len - c]`.
- **Base case:** `dp[0] = 0`.
- **Fill order:** `len = 1 … n`.

**Recursion → memo → tabulation**
1. Memo `f(len)` with the transition above.
2. Tabulate `dp[1..n]`; answer `dp[n]`.
3. Same thing written as unbounded knapsack: for each piece length `c`, for `len = c … n`
   ascending, `dp[len] = max(dp[len], price[c-1] + dp[len-c])`.

## Dry Run

`price = [1, 5, 8, 9, 10, 17, 17, 20]`:

| len | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|-----|---|---|---|---|---|---|---|---|---|
| dp | 0 | 1 | 5 | 8 | 10 | 13 | 17 | 18 | **22** |

`dp[8] = max(…, price[1] + dp[6] = 5 + 17, price[5] + dp[2] = 17 + 5, …) = 22`.

## Complexity

- **Time:** O(n²): n lengths × up to n first-piece choices.
- **Space:** O(n).

## Edge Cases

- `n = 1` → `price[0]`.
- Prices increasing faster than linear → don't cut at all (`dp[n] = price[n-1]`).
- Huge prices → use `long long`.

## Tips & Tricks

- "Unlimited pieces of each size, maximise value, total size = n" → unbounded knapsack.
- Same family as Coin Change (#203/#204) and Maximum Product Cutting (#217).
- The 1D unbounded loop goes **ascending** (pieces reusable); 0/1 knapsack goes descending.
- Track `firstCut[len]` to print the actual pieces.

## Interview Follow-ups

- Print the cut lengths (store the best `c` per length).
- Each cut has a fixed cost `C`: subtract `C` for every extra piece.
- Only certain lengths allowed (Maximum Rope Cuts / cutting into segments x, y, z).
- Maximise product instead of sum (#217).
