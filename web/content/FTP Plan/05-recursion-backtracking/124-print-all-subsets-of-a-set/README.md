---
title: "Print all subsets of a set"
number: 124
slug: 124-print-all-subsets-of-a-set
level: Intermediate
visualizer: subsets
related: dsa/08-recursion-backtracking/problems/01-subsets
difficulty: Medium
patterns: [backtracking, recursion, bit-manipulation]
link: https://leetcode.com/problems/subsets/
---

> 📖 Full deep-dive with more approaches: [Subsets](../../../dsa/08-recursion-backtracking/problems/01-subsets/)

## Problem

Given a set of **distinct** integers, print all of its subsets (the power set), including the
empty set. Any order is accepted.

## Example

```text
Input:  nums = [1, 2, 3]
Output: [1,2,3] [1,2] [1,3] [1] [2,3] [2] [3] []
        (2^3 = 8 subsets)
```

## Approach

**Intuition:** every element is either **in** or **out** of a subset. Walking the elements in
order and branching on that yes/no choice gives a binary tree whose `2^n` leaves are exactly the
subsets. One shared `path` vector is pushed before the "take" branch and popped before the "skip"
branch (choose → explore → un-choose).

1. `dfs(i)`: if `i == n`, record a copy of `path`.
2. Take: `path.push_back(nums[i])`, `dfs(i + 1)`, `path.pop_back()`.
3. Skip: `dfs(i + 1)`.

**Bitmask alternative:** each number `mask` in `0 … 2^n - 1` encodes a subset; bit `j` set means
`nums[j]` is included. Same complexity, no recursion.

## Dry Run

`nums = [1, 2, 3]` (take branch first)

| path at leaf | choices (1, 2, 3) | mask (bit0=1) |
|--------------|-------------------|---------------|
| [1,2,3] | T T T | 111 |
| [1,2] | T T S | 011 |
| [1,3] | T S T | 101 |
| [1] | T S S | 001 |
| [2,3] | S T T | 110 |
| [2] | S T S | 010 |
| [3] | S S T | 100 |
| [] | S S S | 000 |

## Complexity

- **Time:** `O(n · 2^n)`: `2^n` subsets, each copied in `O(n)`.
- **Space:** `O(n)` recursion and `path` (excluding the output).

## Edge Cases

- Empty input → one subset `[]`.
- `n = 1` → `[x]` and `[]`.
- Duplicates in the input → need sorting plus a skip rule (Subsets II).

## Tips & Tricks

- Recognize it: "all combinations / power set / every selection" → take-or-skip recursion.
- Draw the 2-branch tree for `n = 3` once; it is the template for subset sum, combination sum, etc.
- Bitmask loops are perfect when `n ≤ 20` and you need no pruning.
- Common mistake: pushing `path` by reference into the result and then mutating it.

## Interview Follow-ups

- Subsets II with duplicates (LeetCode 90): sort, then skip equal elements at the same level.
- Only subsets of size `k` (Combinations, LeetCode 77).
- Subsets whose sum equals a target (see #123).
