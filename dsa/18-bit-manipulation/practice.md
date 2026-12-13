---
title: Bit Manipulation – Practice Set
type: practice
---

## Easy

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Single Number | XOR cancel | https://leetcode.com/problems/single-number/ | XOR all elements |
| 2 | Number of 1 Bits | Kernighan | https://leetcode.com/problems/number-of-1-bits/ | `n &= n - 1` until 0 |
| 3 | Counting Bits | DP on bits | https://leetcode.com/problems/counting-bits/ | `dp[i] = dp[i >> 1] + (i & 1)` |
| 4 | Power of Two | Single set bit | https://leetcode.com/problems/power-of-two/ | `n > 0 && (n & (n-1)) == 0` |
| 5 | Missing Number | XOR with indices | https://leetcode.com/problems/missing-number/ | XOR 0..n with all values |
| 6 | Hamming Distance | XOR + popcount | https://leetcode.com/problems/hamming-distance/ | `popcount(x ^ y)` |
| 7 | Reverse Bits | Bit-by-bit build | https://leetcode.com/problems/reverse-bits/ | Shift result left, OR in `n & 1` |

## Medium

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Single Number II | Per-bit count mod 3 | https://leetcode.com/problems/single-number-ii/ | Count each bit; `% 3` |
| 2 | Single Number III | XOR + split by bit | https://leetcode.com/problems/single-number-iii/ | `diff & -diff` picks a separating bit |
| 3 | Subsets | Bitmask enumeration | https://leetcode.com/problems/subsets/ | `mask` from 0 to `2^n - 1` |
| 4 | Sum of Two Integers | Carry with AND/XOR | https://leetcode.com/problems/sum-of-two-integers/ | `sum = a ^ b`, `carry = (a & b) << 1` |
| 5 | Bitwise AND of Numbers Range | Common prefix | https://leetcode.com/problems/bitwise-and-of-numbers-range/ | Shift both right until equal |
| 6 | Maximum Product of Word Lengths | Letter masks | https://leetcode.com/problems/maximum-product-of-word-lengths/ | `mask[i] & mask[j] == 0` → no shared letters |
| 7 | Gray Code | Formula | https://leetcode.com/problems/gray-code/ | `i ^ (i >> 1)` |
| 8 | Divide Two Integers | Shift-subtract | https://leetcode.com/problems/divide-two-integers/ | Subtract largest `divisor << k` |

## Hard

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Maximum XOR of Two Numbers in an Array | Binary trie / prefix greedy | https://leetcode.com/problems/maximum-xor-of-two-numbers-in-an-array/ | Build answer bit by bit from MSB |
| 2 | Minimum Number of Work Sessions to Finish the Tasks | Bitmask DP | https://leetcode.com/problems/minimum-number-of-work-sessions-to-finish-the-tasks/ | `dp[mask]` = {sessions, last load} |
| 3 | Shortest Path Visiting All Nodes | BFS over (node, mask) | https://leetcode.com/problems/shortest-path-visiting-all-nodes/ | State = node + visited mask |
| 4 | Find the Shortest Superstring | Bitmask DP (TSP) | https://leetcode.com/problems/find-the-shortest-superstring/ | `dp[mask][last]` |
| 5 | Partition to K Equal Sum Subsets | Bitmask DP | https://leetcode.com/problems/partition-to-k-equal-sum-subsets/ | `dp[mask]` = current bucket fill |
| 6 | Count Total Set Bits (1 to N) | Per-bit pattern | https://www.geeksforgeeks.org/problems/count-total-set-bits-1587115620/1 | Bit i repeats every 2^(i+1) numbers |

## Revision Plan

| Day | What to do |
|---|---|
| Day 1 | Solve the 4 topic problems. Write the 10 one-liners from the README from memory on paper. |
| Day 3 | Missing Number, Hamming Distance, Reverse Bits, Single Number II — no notes. |
| Day 7 | Single Number III, Sum of Two Integers, Subsets (bitmask), Bitwise AND of Numbers Range. |
| Day 21 | Bitmask DP day: Shortest Path Visiting All Nodes, Partition to K Equal Sum Subsets, Maximum XOR. Re-explain why `x & (x-1)` and `x & -x` work. |
