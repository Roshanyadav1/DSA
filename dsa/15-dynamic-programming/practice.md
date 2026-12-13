---
title: Dynamic Programming – Practice Set
type: practice
---

## Easy

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Climbing Stairs | 1D DP | https://leetcode.com/problems/climbing-stairs/ | `dp[i] = dp[i-1] + dp[i-2]` |
| 2 | Min Cost Climbing Stairs | 1D DP | https://leetcode.com/problems/min-cost-climbing-stairs/ | `dp[i] = cost[i] + min(dp[i-1], dp[i-2])` |
| 3 | Fibonacci Number | 1D DP | https://leetcode.com/problems/fibonacci-number/ | Two rolling variables |
| 4 | N-th Tribonacci Number | 1D DP | https://leetcode.com/problems/n-th-tribonacci-number/ | Three rolling variables |
| 5 | Pascal's Triangle | 2D DP | https://leetcode.com/problems/pascals-triangle/ | `row[j] = prev[j-1] + prev[j]` |
| 6 | Counting Bits | DP on bits | https://leetcode.com/problems/counting-bits/ | `dp[i] = dp[i >> 1] + (i & 1)` |
| 7 | Is Subsequence | Two-string DP / two pointers | https://leetcode.com/problems/is-subsequence/ | Greedy pointer works; DP for follow-up |

## Medium

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | House Robber II | 1D DP | https://leetcode.com/problems/house-robber-ii/ | Run House Robber twice: exclude first, exclude last |
| 2 | Unique Paths | 2D grid | https://leetcode.com/problems/unique-paths/ | `dp[r][c] = dp[r-1][c] + dp[r][c-1]` |
| 3 | Minimum Path Sum | 2D grid | https://leetcode.com/problems/minimum-path-sum/ | min of top/left + cell |
| 4 | Coin Change II | Unbounded knapsack (count) | https://leetcode.com/problems/coin-change-ii/ | Coins in outer loop to count combinations |
| 5 | Partition Equal Subset Sum | 0/1 knapsack | https://leetcode.com/problems/partition-equal-subset-sum/ | Subset sum to total/2, reverse loop |
| 6 | Longest Palindromic Subsequence | Interval DP | https://leetcode.com/problems/longest-palindromic-subsequence/ | LCS of s and reverse(s), or `dp[l][r]` |
| 7 | Word Break | 1D DP over string | https://leetcode.com/problems/word-break/ | `dp[i]` = prefix of length i breakable |
| 8 | House Robber III | DP on trees | https://leetcode.com/problems/house-robber-iii/ | Return {rob, skip} pair from DFS |

## Hard

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Edit Distance | Two-string DP | https://leetcode.com/problems/edit-distance/ | Mismatch → 1 + min(insert, delete, replace) |
| 2 | Burst Balloons | Interval DP | https://leetcode.com/problems/burst-balloons/ | Choose the **last** balloon to burst in (l, r) |
| 3 | Russian Doll Envelopes | LIS | https://leetcode.com/problems/russian-doll-envelopes/ | Sort w asc, h desc; LIS on h |
| 4 | Regular Expression Matching | Two-string DP | https://leetcode.com/problems/regular-expression-matching/ | `*` means zero copies (`dp[i][j-2]`) or one more |
| 5 | Distinct Subsequences | Two-string DP | https://leetcode.com/problems/distinct-subsequences/ | Match: use + skip; mismatch: skip |
| 6 | Binary Tree Maximum Path Sum | DP on trees | https://leetcode.com/problems/binary-tree-maximum-path-sum/ | Return best downward path; update global with both arms |
| 7 | Matrix Chain Multiplication | Interval DP | https://www.geeksforgeeks.org/problems/matrix-chain-multiplication0303/1 | Try every split k, fill by length |

## Revision Plan

| Day | What to do |
|---|---|
| Day 1 | Solve Climbing Stairs, House Robber, Coin Change, LCS, 0/1 Knapsack, LIS from this topic. For each, write state / transition / base / order on paper first. |
| Day 3 | Re-solve 3 of them **without notes**, going recursion → memo → tabulation. Do 3 Easy + 2 Medium from the set. |
| Day 7 | Mixed set: Unique Paths, Partition Equal Subset Sum, Word Break, Coin Change II. Time yourself (25 min each). Space-optimise each. |
| Day 21 | Hard day: Edit Distance, Burst Balloons, Russian Doll Envelopes. Then re-explain all 7 families out loud from the topic README with one template each. |
