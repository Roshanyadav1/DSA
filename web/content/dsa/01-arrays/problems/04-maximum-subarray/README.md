---
title: Maximum Subarray
slug: maximum-subarray
difficulty: Medium
order: 4
patterns: [array, kadane, dynamic-programming]
companies: [Amazon, Microsoft, LinkedIn, Apple, Google]
leetcode: https://leetcode.com/problems/maximum-subarray/
visualizer: kadane
---

## Problem

Given an integer array `nums`, find the **contiguous** subarray (at least one element) with the
largest sum and return that sum.

## Examples

```text
Input:  nums = [-2, 1, -3, 4, -1, 2, 1, -5, 4]
Output: 6
Explanation: the subarray [4, -1, 2, 1] has sum 6.
```

```text
Input:  nums = [1]
Output: 1
```

```text
Input:  nums = [5, 4, -1, 7, 8]
Output: 23
Explanation: the whole array.
```

## Constraints

- `1 ≤ nums.length ≤ 10⁵`
- `-10⁴ ≤ nums[i] ≤ 10⁴`

## Intuition

`n ≤ 10⁵` rules out checking all O(n²) subarrays — we need O(n).

Ask: **what is the best subarray that *ends* at index i?** It either

- starts fresh at `i` (just `nums[i]`), or
- extends the best subarray ending at `i - 1`.

If the running sum before `i` is negative, it only drags `nums[i]` down — throw it away and
restart. That one decision per index is **Kadane's algorithm** (a 1-D DP with O(1) memory).

```
 nums:  -2   1  -3   4  -1   2   1  -5   4
 cur :  -2   1  -2   4   3   5   6   1   5
                     ^restart     ^best = 6
```

## Approach 1: Brute Force

For every start `i`, extend `j` from `i` to `n-1` keeping a running sum, track the maximum.
O(n²) time, O(1) space → ~10¹⁰ operations at `n = 10⁵`, too slow. (Triple loop recomputing sums
would be O(n³).)

## Approach 2: Optimal

1. `cur = best = nums[0]`.
2. For `i = 1..n-1`:
   1. `cur = max(nums[i], cur + nums[i])` — restart or extend.
   2. `best = max(best, cur)`.
3. Return `best`.

To also return the subarray, remember `start` when you restart and record `(start, i)` whenever
`best` improves (the solution file does this).

## Dry Run

`nums = [-2, 1, -3, 4, -1, 2, 1, -5, 4]`

| i | nums[i] | cur + nums[i] | cur = max(...) | decision | best |
|---|---|---|---|---|---|
| 0 | -2 | — | -2 | init | -2 |
| 1 | 1 | -1 | 1 | restart | 1 |
| 2 | -3 | -2 | -2 | extend | 1 |
| 3 | 4 | 2 | 4 | restart | 4 |
| 4 | -1 | 3 | 3 | extend | 4 |
| 5 | 2 | 5 | 5 | extend | 5 |
| 6 | 1 | 6 | 6 | extend | **6** |
| 7 | -5 | 1 | 1 | extend | 6 |
| 8 | 4 | 5 | 5 | extend | 6 |

Answer: **6** (indices 3..6).

## Complexity

- **Time:** O(n) — one pass, constant work per element.
- **Space:** O(1) — two variables.

## Edge Cases

- **All negative** (`[-3, -1, -2]`) → answer is the largest element `-1`. Initialising `best = 0`
  would wrongly return 0.
- Single element.
- Large sums → with these constraints `int` is safe (≤ 10⁹), but use `long long` if values are bigger.

## Follow-ups & Interview Tips

- **Return indices** of the subarray — track `start` on restart.
- **Divide and conquer** O(n log n) version is a classic follow-up: answer = max(left half, right
  half, best crossing the middle).
- **Maximum Product Subarray** — track both max and min because a negative flips them.
- **Circular array** — answer = max(Kadane, total − minimum subarray), unless all negative.
- Explain Kadane as DP: `dp[i] = max(nums[i], dp[i-1] + nums[i])`, then note only `dp[i-1]` is needed.

## Related Problems

- [Maximum Product Subarray](https://leetcode.com/problems/maximum-product-subarray/)
- [Maximum Sum Circular Subarray](https://leetcode.com/problems/maximum-sum-circular-subarray/)
- [Best Time to Buy and Sell Stock](../03-best-time-to-buy-sell-stock/)
- [Kadane's Algorithm (GFG)](https://www.geeksforgeeks.org/problems/kadanes-algorithm-1587115620/1)
