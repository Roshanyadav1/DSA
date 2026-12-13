---
title: Combination Sum
slug: combination-sum
difficulty: Medium
order: 3
patterns: [backtracking, recursion, pruning]
companies: [Airbnb, Amazon, Uber, Meta, Snap]
leetcode: https://leetcode.com/problems/combination-sum/
---

## Problem

Given an array of **distinct** positive integers `candidates` and a `target`, return all **unique
combinations** of candidates whose sum equals `target`. The **same number may be used unlimited
times**. Two combinations are the same if they use the same numbers with the same frequencies
(order doesn't matter).

## Examples

```text
Input:  candidates = [2,3,6,7], target = 7
Output: [[2,2,3],[7]]
Explanation: 2+2+3 = 7 and 7 = 7. No other multiset works.
```

```text
Input:  candidates = [2,3,5], target = 8
Output: [[2,2,2,2],[2,3,3],[3,5]]
```

```text
Input:  candidates = [2], target = 1
Output: []
```

## Constraints

- `1 <= candidates.length <= 30`
- `2 <= candidates[i] <= 40`, all distinct
- `1 <= target <= 40`
- The number of unique combinations is < 150.

## Intuition

"Return **all combinations**" → backtracking. Two details make it work:

1. **Avoid order duplicates** (`[2,2,3]` vs `[2,3,2]` vs `[3,2,2]`): only allow picking candidates at
   index **≥ the index of the last pick** (a `start` index). This makes every combination appear in
   non-decreasing index order exactly once.
2. **Unlimited reuse:** after picking `candidates[i]`, recurse with `start = i` (not `i + 1`).

**Pruning:** sort the candidates. If `candidates[i] > remaining`, every later candidate is even
bigger → `break` the loop.

```text
target 7, candidates [2,3,6,7]
                     rem 7
        2/        3|        6|      7\
      rem 5      rem 4     rem 1    rem 0 ✓ [7]
     2/   3\      3|  (6>4 stop)  (7>1 stop)
   rem 3  rem 2   rem 1 ✗
   2/ 3\   (3>2)
 rem1 rem0 ✓ [2,2,3]
  ✗
```

## Approach 1: Brute Force

Recursive "pick any candidate at each step" without a start index, then de-duplicate results by
sorting each combination and inserting into a `set`.

- Time: **exponential, much larger** — explores every ordering of every combination.
- Space: **O(target / min)** depth + the set.

## Approach 2: Optimal

1. Sort `candidates`.
2. `dfs(start, remain)`:
   1. If `remain == 0` → record a copy of `path`; return.
   2. For `i` from `start` to `n − 1`:
      - If `candidates[i] > remain` → `break` (sorted → all later ones too big).
      - **Choose:** `path.push_back(candidates[i])`.
      - **Explore:** `dfs(i, remain − candidates[i])` (`i` again → reuse allowed).
      - **Un-choose:** `path.pop_back()`.
3. Call `dfs(0, target)`.

## Dry Run

`candidates = [2,3,6,7], target = 7`

| path | remain | start | loop choice | outcome |
|---|---|---|---|---|
| [] | 7 | 0 | 2 | recurse |
| [2] | 5 | 0 | 2 | recurse |
| [2,2] | 3 | 0 | 2 | recurse |
| [2,2,2] | 1 | 0 | 2 > 1 | break → back |
| [2,2] | 3 | 0 | 3 | recurse |
| [2,2,3] | 0 | 1 | – | **record [2,2,3]** |
| [2,2] | 3 | 0 | 6 > 3 | break → back |
| [2] | 5 | 0 | 3 | recurse: [2,3] rem 2 → 3 > 2 break |
| [2] | 5 | 0 | 6 > 5 | break → back |
| [] | 7 | 0 | 3 | [3] rem 4 → [3,3] rem 1 → break; 6 > 4 break |
| [] | 7 | 0 | 6 | [6] rem 1 → 6 > 1 break |
| [] | 7 | 0 | 7 | **record [7]** |

Result: **[[2,2,3],[7]]**.

## Complexity

- **Time: O(N^(T/M + 1))** in the worst case, where N = #candidates, T = target, M = smallest
  candidate (tree branching ≤ N, depth ≤ T/M). Pruning makes it far smaller in practice.
- **Space: O(T/M)** — recursion depth and path length (excluding output).

## Edge Cases

- No combination exists (`[2]`, target 1) → empty list.
- Target equals a candidate → that single-element combination.
- Smallest candidate > target → immediate break, empty result.
- Candidates not sorted in the input → sort first or the `break` prune is wrong.

## Follow-ups & Interview Tips

- *Combination Sum II* ([LeetCode 40](https://leetcode.com/problems/combination-sum-ii/)): each number
  once and input has duplicates → recurse with `i + 1` and skip `c[i] == c[i−1]` when `i > start`.
- *Combination Sum III* ([LeetCode 216](https://leetcode.com/problems/combination-sum-iii/)): k numbers from 1..9.
- *Only the count of combinations?* That's unbounded knapsack DP ([Coin Change II](https://leetcode.com/problems/coin-change-ii/)).
- Clearly explain why `start` prevents permutations of the same combination.

## Related Problems

- [Combination Sum II](https://leetcode.com/problems/combination-sum-ii/)
- [Combination Sum III](https://leetcode.com/problems/combination-sum-iii/)
- [Subsets](../01-subsets/)
- [Coin Change II](https://leetcode.com/problems/coin-change-ii/)
- [Combination Sum (GFG)](https://www.geeksforgeeks.org/problems/combination-sum-1587115620/1)
