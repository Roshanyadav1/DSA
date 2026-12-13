---
title: "Fibonacci (DP approach)"
number: 201
slug: 201-fibonacci
level: Basic
related: dsa/15-dynamic-programming/problems/01-climbing-stairs
difficulty: Easy
patterns: [1d-dp, memoization, fibonacci]
link: https://leetcode.com/problems/fibonacci-number/
---

> 📖 Full deep-dive with more approaches: [Climbing Stairs](../../../dsa/15-dynamic-programming/problems/01-climbing-stairs/)

## Problem

The Fibonacci sequence is `F(0) = 0`, `F(1) = 1`, `F(n) = F(n-1) + F(n-2)`.
Given `n` (0 ≤ n ≤ 90), return `F(n)`.

- **Input:** an integer `n`
- **Output:** the n-th Fibonacci number (fits in `long long` for n ≤ 92)

## Example

```text
Input:  n = 10
Output: 55        (0 1 1 2 3 5 8 13 21 34 55)

Input:  n = 0
Output: 0
```

## Approach

This is *the* "hello world" of DP: the plain recursion recomputes the same subproblems
again and again (`F(3)` is computed many times inside `F(6)`), so we store each answer once.

**Brute force:** plain recursion `F(n-1) + F(n-2)`, O(2ⁿ) time, O(n) stack.

**DP formulation**
- **State:** `dp[i]` = the i-th Fibonacci number.
- **Transition:** `dp[i] = dp[i-1] + dp[i-2]`.
- **Base case:** `dp[0] = 0`, `dp[1] = 1`.
- **Fill order:** `i` from 2 up to `n` (each cell needs the two before it).

**Recursion → memo → tabulation → O(1) space**
1. *Memo (top-down):* same recursion, but cache `memo[n]` and return it if already computed.
2. *Tabulation (bottom-up):* build `dp[0..n]` left to right with the transition above.
3. *Space-optimised:* only the last two values are ever read, so keep `prev2, prev1`.

## Dry Run

`n = 6`, space-optimised version:

| i | prev2 | prev1 | cur = prev1 + prev2 |
|---|-------|-------|---------------------|
| 2 | 0 | 1 | 1 |
| 3 | 1 | 1 | 2 |
| 4 | 1 | 2 | 3 |
| 5 | 2 | 3 | 5 |
| 6 | 3 | 5 | 8 |

Answer `F(6) = 8`.

## Complexity

- **Time:** O(n), each value from 2 to n is computed exactly once.
- **Space:** O(n) for memo/tabulation; O(1) for the two-variable version.

## Edge Cases

- `n = 0` → 0 and `n = 1` → 1 (return before the loop).
- Large `n`: `int` overflows after F(46); use `long long` (safe up to F(92)) or take a modulo.
- Negative `n` is invalid input; guard if needed.

## Tips & Tricks

- "Answer for n depends on answers for n-1 and n-2" → 1D DP with two rolling variables.
- Climbing Stairs, House Robber, Decode Ways and Tribonacci are the same skeleton.
- Always write the recurrence + base case first; memo and tabulation fall out of it.
- Common mistake: allocating `dp(n+1)` and then writing `dp[1]` when `n = 0` (out of bounds).

## Interview Follow-ups

- Compute F(n) mod 1e9+7 for n up to 10¹⁸ → matrix exponentiation in O(log n).
- N-th Tribonacci: keep three rolling variables.
- Print the whole sequence up to n, or count how many Fibonacci numbers are ≤ X.
