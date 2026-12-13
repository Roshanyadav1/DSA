---
title: Subsets
slug: subsets
difficulty: Medium
order: 1
patterns: [backtracking, recursion, bit-manipulation]
companies: [Meta, Amazon, Bloomberg, Microsoft, Google]
leetcode: https://leetcode.com/problems/subsets/
visualizer: subsets
---

## Problem

Given an array `nums` of **unique** integers, return **all possible subsets** (the power set).
The result must not contain duplicate subsets; any order is accepted.

## Examples

```text
Input:  nums = [1,2,3]
Output: [[1,2,3],[1,2],[1,3],[1],[2,3],[2],[3],[]]
Explanation: 2^3 = 8 subsets (order of output may differ).
```

```text
Input:  nums = [0]
Output: [[0],[]]
```

```text
Input:  nums = [5,9]
Output: [[5,9],[5],[9],[]]
```

## Constraints

- `1 <= nums.length <= 10`
- `-10 <= nums[i] <= 10`
- All elements are unique.

## Intuition

"Return **all** subsets" → we must enumerate, and `n <= 10` (2¹⁰ = 1024) confirms an exponential
answer is expected. Every element faces one binary decision: **take it or skip it**. That's a
decision tree of depth `n` with `2ⁿ` leaves — one leaf per subset.

```text
                          []                      i = 0 (decide 1)
                take /          \ skip
                 [1]              []              i = 1 (decide 2)
               /     \          /    \
           [1,2]     [1]      [2]     []          i = 2 (decide 3)
           /  \      / \      / \     / \
     [1,2,3][1,2][1,3][1][2,3] [2] [3]  []        i = 3 → record leaf
```

## Approach 1: Brute Force

**Bitmask enumeration:** every number `mask` from `0` to `2ⁿ − 1` encodes a subset — bit `i` set means
"take `nums[i]`".

```text
mask 101 (5) → take nums[0], nums[2] → [1,3]
```

- Time: **O(n · 2ⁿ)** — 2ⁿ masks × n bits each.
- Space: **O(n)** per subset being built (output excluded).

This is actually also optimal in time; it's just less flexible than backtracking (harder to prune or
handle duplicates), so we use backtracking as the main approach.

## Approach 2: Optimal

Backtracking with take / skip (choose → explore → un-choose):

1. `dfs(i)`: if `i == n`, record a **copy** of `path` and return (base case: all decisions made).
2. **Take:** `path.push_back(nums[i])` → `dfs(i + 1)` → `path.pop_back()` (un-choose).
3. **Skip:** `dfs(i + 1)`.
4. Start with `dfs(0)` and an empty `path`.

## Dry Run

`nums = [1,2,3]` (showing the order leaves are recorded)

| call | path before | decision | recorded at leaf |
|---|---|---|---|
| dfs(0) | [] | take 1 | |
| dfs(1) | [1] | take 2 | |
| dfs(2) | [1,2] | take 3 → dfs(3) | [1,2,3] |
| dfs(2) | [1,2] | skip 3 → dfs(3) | [1,2] |
| dfs(1) | [1] | skip 2 → dfs(2), take 3 | [1,3] |
| dfs(2) | [1] | skip 3 | [1] |
| dfs(0) | [] | skip 1 → take 2, take 3 | [2,3] |
| … | [2] | skip 3 | [2] |
| … | [] | skip 2, take 3 | [3] |
| … | [] | skip 3 | [] |

Result: `[[1,2,3],[1,2],[1,3],[1],[2,3],[2],[3],[]]` — 8 subsets.

## Complexity

- **Time: O(n · 2ⁿ)** — 2ⁿ leaves, each copied in O(n). The tree has 2ⁿ⁺¹ − 1 nodes total.
- **Space: O(n)** recursion depth + `path` (excluding the O(n · 2ⁿ) output).

## Edge Cases

- Single element → `[[x], []]`.
- Negative numbers — no special handling.
- The empty subset must always be included.
- If the input had duplicates you'd produce duplicate subsets → see Subsets II (sort + skip).

## Follow-ups & Interview Tips

- *Subsets II* ([LeetCode 90](https://leetcode.com/problems/subsets-ii/)): sort, use the "for-loop
  from start" style and skip `nums[i] == nums[i−1]` when `i > start`.
- *Iterative cascading:* start with `[[]]`; for each number, append it to copies of all existing subsets.
- Mention the bitmask approach — interviewers like seeing both.
- Explain why output size alone forces Ω(n · 2ⁿ) time.

## Related Problems

- [Subsets II](https://leetcode.com/problems/subsets-ii/)
- [Permutations](../02-permutations/)
- [Combination Sum](../03-combination-sum/)
- [Combinations](https://leetcode.com/problems/combinations/)
- [Power Set (GFG)](https://www.geeksforgeeks.org/problems/power-set4302/1)
