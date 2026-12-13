---
title: "Subset sum problem"
number: 123
slug: 123-subset-sum-problem
level: Intermediate
difficulty: Medium
patterns: [backtracking, memoization, dynamic-programming]
link: https://www.geeksforgeeks.org/problems/subset-sum-problem-1611555638/1
---

## Problem

Given an array of non-negative integers `arr` and a target `sum`, decide whether some subset of
`arr` adds up to exactly `sum`. If it does, also show one such subset.

- **Input:** `arr` (`1 ≤ n ≤ 200`), `sum` (`1 ≤ sum ≤ 10^4`).
- **Output:** `true` / `false` (plus one valid subset).

## Example

```text
Input:  arr = [3, 34, 4, 12, 5, 2], sum = 9
Output: true    (4 + 5 = 9, also 3 + 4 + 2)

Input:  arr = [3, 34, 4, 12, 5, 2], sum = 30
Output: false
```

## Approach

**Intuition:** for every element there are two choices, **take it** or **skip it**. That is a
binary recursion tree of depth `n`. Plain backtracking explores all `2^n` leaves, but the state is
only `(index, remaining sum)`, so many branches repeat; caching each state's answer makes it
polynomial.

Brute force: pure take/skip backtracking, `O(2^n)`; fine for `n ≤ 20`, with pruning when
`arr[i] > remaining`.

1. `can(i, rem)`: if `rem == 0` return `true`; if `i == n` return `false`.
2. If `memo[i][rem]` is known, return it.
3. `take = arr[i] <= rem && can(i + 1, rem - arr[i])`; `skip = can(i + 1, rem)`.
4. Store and return `take || skip`.
5. To print a subset, walk from `(0, sum)`: take `arr[i]` whenever `can(i+1, rem-arr[i])` is true.

## Dry Run

`arr = [3, 34, 4, 12, 5, 2], sum = 9` (take branch first)

| i | arr[i] | rem | decision |
|---|--------|-----|----------|
| 0 | 3 | 9 | take → rem 6 |
| 1 | 34 | 6 | too big, skip |
| 2 | 4 | 6 | take → rem 2 |
| 3 | 12 | 2 | too big, skip |
| 4 | 5 | 2 | too big, skip |
| 5 | 2 | 2 | take → rem 0 → **true** (3 + 4 + 2) |

## Complexity

- **Time:** `O(n · sum)`, each `(i, rem)` state is solved once.
- **Space:** `O(n · sum)` for the memo plus `O(n)` recursion (bottom-up 1-D DP needs only `O(sum)`).

## Edge Cases

- `sum = 0` → always `true` (empty subset).
- Elements equal to `0` don't change the answer.
- All elements larger than `sum` → `false`.
- Negative numbers break the `rem` indexing; use a map or offset.

## Tips & Tricks

- Recognize it: "pick some elements to hit an exact total" → take/skip recursion → 0/1 knapsack DP.
- Write the plain recursion first, then add `memo[i][rem]`: that is the classic route to DP.
- 1-D bottom-up: `dp[0] = true; for x in arr: for s = sum..x: dp[s] |= dp[s-x]` (loop `s` **downward**).
- Common mistake: looping `s` upward in 1-D DP, which lets one item be used twice.

## Interview Follow-ups

- Partition Equal Subset Sum (LeetCode 416): target is `total / 2`.
- Count subsets with a given sum, or with a given difference.
- Print **all** subsets with the target sum (pure backtracking, LeetCode 40 Combination Sum II).
- Huge values, small `n` (≈ 40): meet in the middle, `O(2^(n/2) · n)`.
