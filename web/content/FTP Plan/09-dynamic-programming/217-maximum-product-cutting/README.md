---
title: "Maximum Product Cutting"
number: 217
slug: 217-maximum-product-cutting
level: Intermediate
difficulty: Medium
patterns: [1d-dp, unbounded-knapsack, math]
link: https://leetcode.com/problems/integer-break/
---

## Problem

A rope of integer length `n` (n ≥ 2) must be cut into **at least two** integer-length pieces.
Return the maximum possible **product** of the piece lengths.
(Same as LeetCode "Integer Break": split `n` into ≥ 2 positive integers, maximise the product.)

- **Input:** integer `n` (2 ≤ n ≤ 58)
- **Output:** maximum product

## Example

```text
Input:  n = 10
Output: 36       (3 + 3 + 4 → 3·3·4)

Input:  n = 2
Output: 1        (1 + 1)
```

## Approach

Pick the **first piece** `j`. The rest, `i - j`, can either be left **uncut** (worth `i - j`)
or cut further (worth `dp[i - j]`). Take whichever is bigger. The "uncut" option matters
because `dp[]` forces at least one cut: `dp[3] = 2` but leaving a 3 whole is worth 3.

**Brute force:** recursion over every first piece, exponential.

**DP formulation**
- **State:** `dp[i]` = max product for length `i` with **at least one cut**.
- **Transition:** `dp[i] = max over j in [1, i-1] of j · max(i - j, dp[i - j])`.
- **Base case:** `dp[1] = 1` (never used as an answer, only as a helper), `dp[2] = 1`.
- **Fill order:** `i = 2 … n`.

**Recursion → memo → tabulation → math**
1. Memo `f(i)` with the transition above.
2. Tabulate `dp[2..n]`.
3. Math shortcut: use as many 3s as possible; if the remainder is 1, turn `3 + 1` into `2 + 2`. O(1) / O(log n).

## Dry Run

| i | best split | dp[i] |
|---|-----------|-------|
| 2 | 1·1 | 1 |
| 3 | 1·2 | 2 |
| 4 | 2·2 | 4 |
| 5 | 2·3 | 6 |
| 6 | 3·3 | 9 |
| 7 | 3·4 | 12 |
| 8 | 2·max(6, dp[6]=9) = 18 | 18 |
| 9 | 3·max(6, dp[6]=9) = 27 | 27 |
| 10 | 3·max(7, dp[7]=12) = 36 | **36** |

## Complexity

- **Time:** O(n²) for the DP (O(1) with the 3s rule).
- **Space:** O(n).

## Edge Cases

- `n = 2` → 1, `n = 3` → 2 (forced cut makes the answer smaller than `n`).
- For a "cutting is optional" variant, the answer for `n ≤ 3` would be `n` itself.
- Large `n` (GFG version up to 100) overflows `int`; use `long long` or a modulo.

## Tips & Tricks

- "Split a number / rope to maximise product" → `j · max(i-j, dp[i-j])`.
- Remember the **max(i-j, dp[i-j])** term; forgetting it gives wrong answers for small i.
- Intuition for 3s: `3·3 > 2·2·2` and any piece ≥ 5 is better split (`2·(k-2) > k`).
- Same "first piece + optimal rest" shape as Rod Cutting (#216).

## Interview Follow-ups

- Return the product modulo 1e9+7 for `n` up to 10⁹ (Cutting Rope II): 3s rule + fast power.
- At least `k` pieces / exactly `k` pieces: add a piece-count dimension.
- Maximise the sum of `price[len]` instead → Rod Cutting (#216).
