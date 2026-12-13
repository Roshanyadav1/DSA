---
title: "Two Sum problem"
number: 14
slug: 014-two-sum-problem
level: Intermediate
visualizer: two-sum-hashmap
related: dsa/03-hashing/problems/01-two-sum
difficulty: Easy
patterns: [hashing, complement-lookup]
link: https://leetcode.com/problems/two-sum/
---

> 📖 Full deep-dive with more approaches: [Two Sum](../../../dsa/03-hashing/problems/01-two-sum/)

## Problem

Given an integer array `nums` and an integer `target`, return the **indices** `[i, j]` of two
different elements with `nums[i] + nums[j] == target`. Assume exactly one answer exists.

- Input: `nums`, `target`
- Output: two indices

## Example

```text
Input:  nums = [2, 7, 11, 15], target = 9
Output: [0, 1]      (2 + 7 = 9)

Input:  nums = [3, 2, 4], target = 6
Output: [1, 2]
```

## Approach

Brute force: check every pair `i < j`, O(n²) time and O(1) space.

Intuition: for each `x`, the partner we need is fixed: `target - x`. Instead of searching for it,
remember every value already seen in a hash map (`value -> index`). The check then takes O(1).
Looking up **before** inserting stops an element from pairing with itself.

1. `seen = {}` (value -> index).
2. For `i = 0..n-1`: compute `need = target - nums[i]`.
3. If `need` is in `seen`, return `{seen[need], i}`.
4. Otherwise store `seen[nums[i]] = i`.

## Dry Run

`nums = [3, 2, 4]`, `target = 6`

| i | nums[i] | need | seen before | found? |
|---|---|---|---|---|
| 0 | 3 | 3 | {} | no, so add 3:0 |
| 1 | 2 | 4 | {3:0} | no, so add 2:1 |
| 2 | 4 | 2 | {3:0, 2:1} | **yes, return [1, 2]** |

## Complexity

- Time: **O(n)** on average, one pass with O(1) hash operations.
- Space: **O(n)** for the map.

## Edge Cases

- Duplicate values (`[3, 3]`, target 6): lookup-before-insert handles them correctly.
- Negative numbers and zero.
- `target - x` overflowing `int` for extreme values (use `long long` if needed).
- No answer (if not guaranteed): return `{-1, -1}`.

## Tips & Tricks

- Signal: "find a pair with sum/difference X" in an **unsorted** array calls for a hash map of complements.
- If the array is **sorted**, use two pointers instead with O(1) space.
- Memory hook: "for each number, ask: have I already met my partner?"
- Common mistake: inserting every element first, then looking up, which lets `x` pair with itself when `x == target/2`.

## Interview Follow-ups

- Return all unique value pairs (sort + two pointers, skip duplicates).
- Two Sum II on a sorted array (two pointers).
- 3Sum / 4Sum.
- Count the pairs with a given sum (see problem #18).
