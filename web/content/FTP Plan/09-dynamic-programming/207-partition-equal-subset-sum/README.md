---
title: "Partition Equal Subset Sum"
number: 207
slug: 207-partition-equal-subset-sum
level: Basic
difficulty: Medium
patterns: [knapsack, subset-sum, boolean-dp]
link: https://leetcode.com/problems/partition-equal-subset-sum/
---

## Problem

Given an array of positive integers `nums`, decide whether it can be split into **two subsets
with equal sums** (every element goes to exactly one subset).

- **Input:** `nums[]`
- **Output:** `true` / `false`

## Example

```text
Input:  nums = [1, 5, 11, 5]
Output: true      ([1, 5, 5] and [11], both sum to 11)

Input:  nums = [1, 2, 3, 5]
Output: false     (total 11 is odd)
```

## Approach

If the two halves are equal, each one sums to `total / 2`. So the question becomes:
**is there a subset with sum `total / 2`?** (the rest automatically forms the other half).
That is exactly Subset Sum (#206). An odd total can be rejected immediately.

**Brute force:** try all 2ⁿ ways of assigning elements to the two sides, O(2ⁿ).

**DP formulation**
- **State:** `dp[i][s]` = true if some subset of the first `i` numbers sums to `s`.
- **Transition:** `dp[i][s] = dp[i-1][s] || dp[i-1][s - nums[i-1]]` (second only if it fits).
- **Base case:** `dp[i][0] = true`.
- **Fill order:** numbers left to right; `s` from 0 to `target`.

**Recursion → memo → tabulation**
1. `total = Σ nums`; if odd, return false. `target = total / 2`.
2. Memo version: `f(i, s)` take/skip cached on `(i, s)`.
3. Tabulated 1D: `dp[0] = true`; for each `x`, for `s = target … x`: `dp[s] |= dp[s - x]`.
4. Return `dp[target]` (you can stop early once it becomes true).

## Dry Run

`nums = [1, 5, 11, 5]`, `total = 22`, `target = 11`:

| number | reachable sums ≤ 11 | dp[11] |
|--------|---------------------|--------|
| start | {0} | false |
| 1 | {0, 1} | false |
| 5 | {0, 1, 5, 6} | false |
| 11 | {0, 1, 5, 6, 11} | **true** |
| 5 | {0, 1, 5, 6, 10, 11} | true |

## Complexity

- **Time:** O(n · total/2), one pass over the target row per number.
- **Space:** O(total/2) for the 1D row.

## Edge Cases

- Odd total → false immediately.
- A single element (e.g. `[2]`) → false: target 1 is unreachable.
- Any element greater than `target` → false (it alone exceeds half).

## Tips & Tricks

- "Split into two groups with equal / minimum-difference sums" → subset sum to `total / 2`.
- Always check parity first; it's a free O(n) pruning.
- 1D row must iterate **downwards** (each number used once).
- `bitset<10001> b(1); for x: b |= b << x;` then test `b[target]`: very short and fast.

## Interview Follow-ups

- Minimum subset-sum difference: largest reachable `s ≤ total/2`, answer `total - 2s`.
- Partition into k equal-sum subsets (LeetCode 698): backtracking or bitmask DP.
- Target Sum (LeetCode 494): assign +/−; reduces to counting subsets with sum `(total + target)/2`.
- Last Stone Weight II: same as minimum difference.
