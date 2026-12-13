---
title: House Robber
slug: house-robber
difficulty: Medium
order: 2
patterns: [dynamic-programming, 1d-dp, take-or-skip]
companies: [Amazon, Google, Microsoft, Cisco]
leetcode: https://leetcode.com/problems/house-robber/
---

## Problem

Houses stand in a row; house `i` holds `nums[i]` money. You may rob any set of houses **except
two adjacent ones** (adjacent robberies trigger the alarm). Return the maximum money you can rob.

## Examples

```text
Input:  nums = [1, 2, 3, 1]
Output: 4
Explanation: Rob house 0 (1) and house 2 (3) → 1 + 3 = 4.
```

```text
Input:  nums = [2, 7, 9, 3, 1]
Output: 12
Explanation: Rob houses 0, 2, 4 → 2 + 9 + 1 = 12.
```

```text
Input:  nums = [2, 1, 1, 2]
Output: 4
Explanation: Rob houses 0 and 3 → 2 + 2. (Skipping TWO houses in a row is allowed.)
```

## Constraints

- `1 <= nums.length <= 100`
- `0 <= nums[i] <= 400`

## Intuition

At every house you make a binary choice: **rob it** or **skip it**.

- **Skip** house `i` → best is whatever you had up to house `i-1`.
- **Rob** house `i` → you can't have robbed `i-1`, so best is (best up to `i-2`) + `nums[i]`.

Greedy "take every other house" fails on `[2, 1, 1, 2]` (gives 3, answer 4), so we need to try
both choices — and the subproblem "best up to house k" repeats → DP.

| Step | Answer |
|---|---|
| State | `dp[i]` = max money robbing among the first `i` houses (`nums[0..i-1]`) |
| Transition | `dp[i] = max(dp[i-1], dp[i-2] + nums[i-1])` (skip vs rob house `i-1`) |
| Base case | `dp[0] = 0` (no houses), `dp[1] = nums[0]` |
| Order | `i = 2 .. n` |
| Answer | `dp[n]` |

## Approach 1: Brute Force

**Recursion** over the last house index `i` (0-based):

```cpp
int rob(int i, vector<int>& nums) {
    if (i < 0) return 0;                                   // no houses left
    return max(rob(i - 1, nums),                           // skip house i
               rob(i - 2, nums) + nums[i]);                // rob house i
}
// answer = rob(n - 1, nums)
```

Every call spawns two calls → `O(2^n)` time, `O(n)` stack. `rob(i-2)` is reached from both
`rob(i)` and `rob(i-1)` → overlapping subproblems.

## Approach 2: Optimal

### 2a. Memoization

1. `memo[i] = -1` for all `i`.
2. `rob(i)`: if `i < 0` return 0; if `memo[i] != -1` return it.
3. `memo[i] = max(rob(i-1), rob(i-2) + nums[i])`.
4. Answer `rob(n-1)`. Time `O(n)`, space `O(n)`.

### 2b. Tabulation

1. `dp` of size `n+1`; `dp[0] = 0`, `dp[1] = nums[0]`.
2. For `i = 2..n`: `dp[i] = max(dp[i-1], dp[i-2] + nums[i-1])`.
3. Return `dp[n]`.

### 2c. Space-optimised

1. Only `dp[i-1]` and `dp[i-2]` are used → two variables `prev1`, `prev2` (both start at 0).
2. For each `x` in `nums`: `cur = max(prev1, prev2 + x); prev2 = prev1; prev1 = cur`.
3. Return `prev1`. `O(1)` space.

## Dry Run

Tabulation on `nums = [1, 2, 3, 1]`:

| i | house robbed? (nums[i-1]) | skip = dp[i-1] | rob = dp[i-2] + nums[i-1] | dp[i] | dp table |
|---|---|---|---|---|---|
| 0 | – | – | – | 0 | [0] |
| 1 | nums[0] = 1 | – | – | 1 (base) | [0, 1] |
| 2 | nums[1] = 2 | 1 | 0 + 2 = 2 | 2 | [0, 1, 2] |
| 3 | nums[2] = 3 | 2 | 1 + 3 = 4 | 4 | [0, 1, 2, 4] |
| 4 | nums[3] = 1 | 4 | 2 + 1 = 3 | **4** | [0, 1, 2, 4, 4] |

Answer `dp[4] = 4`.

Second example `[2, 7, 9, 3, 1]` → `dp = [0, 2, 7, 11, 11, 12]` → **12**.

## Complexity

| Version | Time | Space |
|---|---|---|
| Recursion | O(2ⁿ) | O(n) stack |
| Memoization | O(n) | O(n) memo + O(n) stack |
| Tabulation | O(n) | O(n) |
| Optimised | O(n) | O(1) |

`n` states, O(1) work each.

## Edge Cases

- Single house → `nums[0]`.
- Two houses → `max(nums[0], nums[1])`.
- All zeros → 0.
- Best answer skips two in a row (`[2,1,1,2]`) — DP handles it because `dp[i-1]` already carries
  the best "skip" result forward.

## Follow-ups & Interview Tips

- **House Robber II (circular street):** first and last are adjacent. Answer =
  `max(robRange(0, n-2), robRange(1, n-1))`.
- **House Robber III (binary tree):** DFS returns `{rob, skip}` pair per node — DP on trees.
- **Delete and Earn:** bucket values, then it is exactly House Robber on the bucket array.
- **Which houses?** Keep the full `dp` table and backtrack: if `dp[i] == dp[i-1]` house `i-1` was
  skipped, else it was robbed and jump to `i-2`.
- Say out loud why greedy fails, with the `[2,1,1,2]` counter-example.

## Related Problems

- [House Robber II](https://leetcode.com/problems/house-robber-ii/)
- [House Robber III](https://leetcode.com/problems/house-robber-iii/)
- [Delete and Earn](https://leetcode.com/problems/delete-and-earn/)
- [Maximum Sum of Non-Adjacent Elements (GFG)](https://www.geeksforgeeks.org/problems/stickler-theif-1587115621/1)
- [Climbing Stairs](../01-climbing-stairs/)
