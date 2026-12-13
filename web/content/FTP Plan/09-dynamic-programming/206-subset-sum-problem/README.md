---
title: "Subset Sum Problem"
number: 206
slug: 206-subset-sum-problem
level: Basic
difficulty: Medium
patterns: [knapsack, take-or-skip, boolean-dp]
link: https://www.geeksforgeeks.org/problems/subset-sum-problem-1611555638/1
---

## Problem

Given an array of non-negative integers `arr[]` and a value `sum`, decide whether **some subset**
of `arr` adds up exactly to `sum`. Each element can be used at most once.

- **Input:** `arr[]` (n elements), integer `sum`
- **Output:** `true` / `false`

## Example

```text
Input:  arr = [3, 34, 4, 12, 5, 2], sum = 9
Output: true      (4 + 5, or 3 + 4 + 2)

Input:  arr = [3, 34, 4, 12, 5, 2], sum = 30
Output: false     (everything except 34 only adds to 26)
```

## Approach

This is 0/1 knapsack where "value" doesn't matter: we only ask whether a capacity can be filled
**exactly**. For every element we either skip it or take it, and the question "can the first i
elements make s?" only depends on the first i-1 elements.

**Brute force:** try all 2ⁿ subsets, O(2ⁿ · n) or O(2ⁿ) with recursion.

**DP formulation**
- **State:** `dp[i][s]` = true if some subset of the first `i` elements sums to `s`.
- **Transition:** `dp[i][s] = dp[i-1][s] || (arr[i-1] ≤ s && dp[i-1][s - arr[i-1]])`.
- **Base case:** `dp[i][0] = true` (empty subset); `dp[0][s>0] = false`.
- **Fill order:** elements `i = 1 … n`; sums `0 … sum`.

**Recursion → memo → tabulation → 1D**
1. Recursion `f(i, s)` with take/skip; memoize on `(i, s)` (store -1/0/1).
2. Tabulate the `(n+1) × (sum+1)` boolean table.
3. Compress to one row, iterating `s` **from `sum` down** so each element is used once.

## Dry Run

`arr = [3, 34, 4, 12, 5, 2], sum = 9` — set of reachable sums (≤ 9) after each element:

| element | reachable sums | dp[9]? |
|---------|----------------|--------|
| start | {0} | false |
| 3 | {0, 3} | false |
| 34 | {0, 3} (too big) | false |
| 4 | {0, 3, 4, 7} | false |
| 12 | {0, 3, 4, 7} | false |
| 5 | {0, 3, 4, 5, 7, 8, 9} | **true** |
| 2 | {0, 2, 3, 4, 5, 6, 7, 8, 9} | true |

## Complexity

- **Time:** O(n · sum), one cell per (element, sum).
- **Space:** O(n · sum) for 2D, O(sum) for the 1D row.

## Edge Cases

- `sum = 0` → true (empty subset).
- Elements larger than `sum` can never be taken; they're skipped automatically.
- Zeros in the array don't change the boolean answer (but matter when *counting*, see #208).
- Negative numbers break the table indexing; shift by the total negative sum if required.

## Tips & Tricks

- "Can a subset reach exactly X?" → boolean knapsack; `dp[0] = true` is the seed.
- Same skeleton powers Partition Equal Subset Sum (#207) and Count Subsets (#208).
- 1D row: loop `s` **descending**; ascending would let one element be reused.
- A `bitset<MAXS>` version: `bits |= bits << a` gives a 64× speed-up.

## Interview Follow-ups

- Partition into two equal-sum halves (#207): target = total / 2.
- Count subsets with the given sum (#208): `||` becomes `+`.
- Minimum subset-sum difference: find the reachable sum closest to total / 2.
- Print one valid subset by backtracking through the 2D table.
