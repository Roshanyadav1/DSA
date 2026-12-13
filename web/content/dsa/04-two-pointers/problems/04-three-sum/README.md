---
title: 3Sum
slug: three-sum
difficulty: Medium
order: 4
patterns: [two-pointers, sorting, array]
companies: [Meta, Amazon, Google, Microsoft, Apple]
leetcode: https://leetcode.com/problems/3sum/
---

## Problem

Given an integer array `nums`, return **all unique triplets** `[nums[i], nums[j], nums[k]]` with
`i`, `j`, `k` distinct and `nums[i] + nums[j] + nums[k] == 0`. The answer must not contain duplicate
triplets (as value sets); order of triplets and of numbers inside them doesn't matter.

## Examples

```text
Input:  nums = [-1, 0, 1, 2, -1, -4]
Output: [[-1, -1, 2], [-1, 0, 1]]
Explanation: (-1)+0+1 = 0 appears twice using different -1s, but is reported once.
```

```text
Input:  nums = [0, 1, 1]
Output: []
```

```text
Input:  nums = [0, 0, 0, 0]
Output: [[0, 0, 0]]
```

## Constraints

- `3 ≤ nums.length ≤ 3000`
- `-10⁵ ≤ nums[i] ≤ 10⁵`

## Intuition

`n ≤ 3000` → O(n³) = 2.7·10¹⁰ is too slow, O(n²) = 9·10⁶ is fine.

Fix the first number `a = nums[i]`; we now need a **pair** in the rest summing to `−a`. That's
Two Sum II — so **sort** the array and run converging pointers on `nums[i+1..n−1]`.

Sorting also solves the duplicate problem: equal values become neighbours, so we can **skip** them.

```
 sorted: [-4, -1, -1, 0, 1, 2]
           i   l              r     -4: need +4 -> no pair
               i  l           r     -1: need +1 -> (-1, 2) ✓  then (0, 1) ✓
                   i                -1 again -> SKIP (same anchor value)
                      i  l  r       0: need 0 -> (1, 2) sums to 3 > 0 -> none
```

## Approach 1: Brute Force

Three nested loops over `i < j < k`, insert sorted triplets into a `set<vector<int>>` to dedupe.
O(n³ log n) time, O(answer) space — too slow.

Intermediate: fix `i`, then use a hash set for the Two Sum on the rest → O(n²) time but O(n)
space and messy deduplication.

## Approach 2: Optimal

1. Sort `nums`.
2. For `i = 0 .. n−3`:
   1. If `nums[i] > 0` → break (all remaining numbers are positive; sum can't be 0).
   2. If `i > 0` and `nums[i] == nums[i−1]` → continue (duplicate anchor).
   3. `l = i + 1`, `r = n − 1`.
   4. While `l < r`:
      - `sum = nums[i] + nums[l] + nums[r]`.
      - `sum < 0` → `l++`; `sum > 0` → `r--`.
      - `sum == 0` → record triplet; `l++`, `r--`; then skip while `nums[l] == nums[l−1]` and
        while `nums[r] == nums[r+1]`.
3. Return results.

## Dry Run

Sorted `nums = [-4, -1, -1, 0, 1, 2]`

| i | nums[i] | l | r | nums[l] | nums[r] | sum | action |
|---|---|---|---|---|---|---|---|
| 0 | -4 | 1 | 5 | -1 | 2 | -3 | l++ |
| 0 | -4 | 2 | 5 | -1 | 2 | -3 | l++ |
| 0 | -4 | 3 | 5 | 0 | 2 | -2 | l++ |
| 0 | -4 | 4 | 5 | 1 | 2 | -1 | l++ → l == r, stop |
| 1 | -1 | 2 | 5 | -1 | 2 | 0 | **record [-1,-1,2]**; l=3, r=4 |
| 1 | -1 | 3 | 4 | 0 | 1 | 0 | **record [-1,0,1]**; l=4, r=3 stop |
| 2 | -1 | — | — | — | — | — | duplicate anchor → skip |
| 3 | 0 | 4 | 5 | 1 | 2 | 3 | r-- → stop |

Result: `[[-1,-1,2], [-1,0,1]]`.

## Complexity

- **Time:** O(n²) — O(n log n) sort + O(n) anchors × O(n) two-pointer scan.
- **Space:** O(1) extra besides the output (O(log n) for sorting).

## Edge Cases

- All zeros → exactly one `[0,0,0]`.
- No solution → empty list.
- Many duplicates (`[-2,0,0,2,2]`) → skip logic must apply to both `l` and `r`.
- Fewer than 3 non-positive / non-negative numbers → early break helps.

## Follow-ups & Interview Tips

- **3Sum Closest** → same loop, track the sum with min `|sum − target|`.
- **3Sum Smaller** (count triplets with sum < target) → when `sum < target`, add `r − l` at once.
- **4Sum / kSum** → recursively fix elements; base case is two pointers; use `long long`.
- Explain the duplicate-skipping lines carefully — this is where most candidates slip.
- Mention why sorting is OK here: we return values, not indices.

## Related Problems

- [Two Sum II](../02-two-sum-ii-sorted/)
- [3Sum Closest](https://leetcode.com/problems/3sum-closest/)
- [4Sum](https://leetcode.com/problems/4sum/)
- [Find triplets with zero sum (GFG)](https://www.geeksforgeeks.org/problems/find-triplets-with-zero-sum/1)
