---
title: Two Sum
slug: two-sum
difficulty: Easy
order: 1
patterns: [hashing, array]
companies: [Amazon, Google, Meta, Apple, Microsoft]
leetcode: https://leetcode.com/problems/two-sum/
visualizer: two-sum-hashmap
---

## Problem

Given an integer array `nums` and an integer `target`, return the **indices** of the two numbers
that add up to `target`. Exactly one valid answer exists, and you may not use the same element
twice. The indices can be returned in any order.

## Examples

```text
Input:  nums = [2, 7, 11, 15], target = 9
Output: [0, 1]
Explanation: nums[0] + nums[1] = 2 + 7 = 9.
```

```text
Input:  nums = [3, 2, 4], target = 6
Output: [1, 2]
Explanation: 2 + 4 = 6. Note 3 + 3 is not allowed (same element).
```

```text
Input:  nums = [3, 3], target = 6
Output: [0, 1]
```

## Constraints

- `2 ≤ nums.length ≤ 10⁴`
- `-10⁹ ≤ nums[i], target ≤ 10⁹`
- Exactly one valid answer exists.

## Intuition

For each number `x`, the partner we need is fixed: `target − x` (the **complement**). The brute
force searches the whole array for it. Instead, **remember every number we've already passed** in a
hash map `value → index`; then "have I seen the complement?" is an O(1) lookup.

```
 target = 9
 i=0  x=2   need 7   map {}            -> not found, store 2:0
 i=1  x=7   need 2   map {2:0}         -> FOUND at 0  => [0, 1]
```

Check **before** inserting the current element, so an element never pairs with itself
(`[3, 2, 4]`, target 6 must not return `[0, 0]`).

## Approach 1: Brute Force

Two nested loops over all pairs `i < j`; return when `nums[i] + nums[j] == target`.
O(n²) time, O(1) space. (Sorting + two pointers is O(n log n) but loses original indices unless you
sort index pairs.)

## Approach 2: Optimal

1. Create `unordered_map<int,int> seen` (value → index).
2. For `i = 0..n-1`:
   1. `need = target − nums[i]`.
   2. If `need` is in `seen` → return `{seen[need], i}`.
   3. Otherwise `seen[nums[i]] = i`.
3. (Unreachable given the guarantee) return `{}`.

## Dry Run

`nums = [3, 2, 4]`, `target = 6`

| i | nums[i] | need = 6 − nums[i] | seen before | found? | seen after |
|---|---|---|---|---|---|
| 0 | 3 | 3 | {} | no | {3:0} |
| 1 | 2 | 4 | {3:0} | no | {3:0, 2:1} |
| 2 | 4 | 2 | {3:0, 2:1} | **yes → index 1** | return **[1, 2]** |

## Complexity

- **Time:** O(n) — one pass, O(1) average per lookup/insert.
- **Space:** O(n) — the map may hold every element.

## Edge Cases

- Duplicates that form the answer (`[3, 3]`, target 6) — works because we check before inserting.
- Negative numbers and zero — no special handling needed.
- `target − nums[i]` can reach ±2·10⁹ which overflows `int` only in pathological inputs; use
  `long long` if constraints are wider.

## Follow-ups & Interview Tips

- **Sorted input** → Two Sum II with two pointers, O(1) space (see Two Pointers topic).
- **Return all pairs / count pairs** → store counts instead of one index.
- **Data-structure version** (Two Sum III: `add` / `find`) → trade-off between fast add and fast find.
- **3Sum / 4Sum** build on this: fix elements, then run Two Sum on the rest.
- Say the trade-off aloud: "O(n) extra memory to go from O(n²) to O(n) time."

## Related Problems

- [Two Sum II - Input Array Is Sorted](../../../04-two-pointers/problems/02-two-sum-ii-sorted/)
- [3Sum](../../../04-two-pointers/problems/04-three-sum/)
- [4Sum II](https://leetcode.com/problems/4sum-ii/)
- [Two Sum IV - Input is a BST](https://leetcode.com/problems/two-sum-iv-input-is-a-bst/)
