---
title: "Matrix Chain Multiplication"
number: 213
slug: 213-matrix-chain-multiplication
level: Intermediate
difficulty: Hard
patterns: [interval-dp, partition-dp]
link: https://www.geeksforgeeks.org/problems/matrix-chain-multiplication0303/1
---

## Problem

You are given `n` matrices `A1 … An` as an array `p[]` of length `n + 1`, where matrix `Ai` has
dimensions `p[i-1] × p[i]`. Multiplying an `a × b` matrix by a `b × c` matrix costs `a·b·c`
scalar multiplications. Choose the parenthesisation that **minimises the total cost** of
computing `A1·A2·…·An`, and return that cost.

- **Input:** `p[]` (length n + 1, n ≥ 1)
- **Output:** minimum number of scalar multiplications

## Example

```text
Input:  p = [1, 2, 3, 4, 3]       (A1:1×2, A2:2×3, A3:3×4, A4:4×3)
Output: 30                        (((A1·A2)·A3)·A4 = 6 + 12 + 12)

Input:  p = [10, 20, 30]
Output: 6000                      (only one product: 10·20·30)
```

## Approach

Whatever the parenthesisation, there is a **last multiplication** that splits the chain into
`(Ai … Ak)·(Ak+1 … Aj)`. Its cost is the cost of each side plus `p[i-1]·p[k]·p[j]` for the
final product. Trying every split point `k` and taking the cheapest gives the answer: a classic
**interval / partition DP**.

**Brute force:** try every split recursively (Catalan number of trees), exponential.

**DP formulation**
- **State:** `dp[i][j]` = min cost to multiply `Ai … Aj` (1-indexed).
- **Transition:** `dp[i][j] = min over k in [i, j-1] of dp[i][k] + dp[k+1][j] + p[i-1]·p[k]·p[j]`.
- **Base case:** `dp[i][i] = 0` (a single matrix needs no multiplication).
- **Fill order:** by chain length `len = 2 … n` (or `i` descending, `j` ascending), so both halves are ready.

**Recursion → memo → tabulation**
1. Memo `f(i, j)` with the transition above, cached in an n × n table.
2. Tabulate by increasing length; answer `dp[1][n]`.

## Dry Run

`p = [1, 2, 3, 4, 3]`:

| interval | candidates (k: left + right + merge) | dp |
|----------|--------------------------------------|----|
| [1,2] | k=1: 0 + 0 + 1·2·3 | 6 |
| [2,3] | k=2: 2·3·4 | 24 |
| [3,4] | k=3: 3·4·3 | 36 |
| [1,3] | k=1: 0+24+8 = 32; k=2: 6+0+12 = 18 | 18 |
| [2,4] | k=2: 0+36+18 = 54; k=3: 24+0+24 = 48 | 48 |
| [1,4] | k=1: 0+48+6 = 54; k=2: 6+36+9 = 51; k=3: 18+0+12 = 30 | **30** |

## Complexity

- **Time:** O(n³): O(n²) intervals, O(n) split points each.
- **Space:** O(n²) for the table.

## Edge Cases

- One matrix (`p` of length 2) → 0.
- Two matrices → exactly `p[0]·p[1]·p[2]`.
- Costs can exceed `int` for big dimensions; use `long long`.

## Tips & Tricks

- "Best way to split / merge / parenthesise a range" → interval DP with a split point `k`.
- Template: `for len, for i, j = i+len-1, for k in [i, j)`. Same as Burst Balloons, Boolean
  Parenthesization, Palindrome Partitioning (#215), Minimum Cost to Cut a Stick.
- Off-by-one trap: matrix `Ai` is `p[i-1] × p[i]`, so the merge cost is `p[i-1]·p[k]·p[j]`.
- Fill by **length**, never plain `i` ascending (the right half isn't ready).

## Interview Follow-ups

- Print the optimal parenthesisation: store the best `k` in `split[i][j]` and recurse.
- Burst Balloons (LeetCode 312): same structure, "last balloon burst" instead of "last product".
- Minimum Cost to Cut a Stick (LeetCode 1547).
- Knuth optimisation reduces some interval DPs to O(n²) (not applicable to MCM directly).
