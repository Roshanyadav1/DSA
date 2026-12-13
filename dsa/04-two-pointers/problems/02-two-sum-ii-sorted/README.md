---
title: Two Sum II - Input Array Is Sorted
slug: two-sum-ii-sorted
difficulty: Medium
order: 2
patterns: [two-pointers, array, binary-search]
companies: [Amazon, Adobe, Apple, Bloomberg]
leetcode: https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/
visualizer: two-pointers-pair-sum
---

## Problem

Given a **1-indexed** array `numbers` sorted in non-decreasing order, find two numbers that add up
to `target`. Return their indices `[index1, index2]` (1-based, `index1 < index2`). Exactly one
solution exists, you may not use the same element twice, and you must use only **O(1) extra space**.

## Examples

```text
Input:  numbers = [2, 7, 11, 15], target = 9
Output: [1, 2]
Explanation: 2 + 7 = 9 (1-based indices 1 and 2).
```

```text
Input:  numbers = [2, 3, 4], target = 6
Output: [1, 3]
```

```text
Input:  numbers = [-1, 0], target = -1
Output: [1, 2]
```

## Constraints

- `2 ≤ numbers.length ≤ 3 · 10⁴`
- `-1000 ≤ numbers[i] ≤ 1000`, sorted non-decreasing
- `-1000 ≤ target ≤ 1000`
- Exactly one solution.

## Intuition

Two clues: the array is **sorted**, and extra space must be **O(1)** (so no hash map). Start with
the smallest and largest elements:

```
  l                         r
 [2,   3,   4,   7,  11,  15]     target 9
 2 + 15 = 17 > 9  -> 15 is too big for ANY partner (2 is the smallest) -> r--
 2 + 11 = 13 > 9  -> r--
 2 +  7 =  9  ✓
```

- Sum too **big** → the right element is useless → `r--`.
- Sum too **small** → the left element is useless → `l++`.

Every step throws away one element for good, so at most `n − 1` steps.

## Approach 1: Brute Force

Check all pairs `i < j`: O(n²). A better intermediate: for each `i`, **binary search** for
`target − numbers[i]` in `numbers[i+1..]` → O(n log n), O(1) space.

## Approach 2: Optimal

1. `l = 0`, `r = n − 1`.
2. While `l < r`:
   1. `sum = numbers[l] + numbers[r]`.
   2. If `sum == target` → return `{l + 1, r + 1}` (convert to 1-based).
   3. If `sum < target` → `l++`; else `r--`.
3. Return `{}` (unreachable by the guarantee).

## Dry Run

`numbers = [2, 7, 11, 15]`, `target = 9`

| Step | l | r | numbers[l] | numbers[r] | sum | action |
|---|---|---|---|---|---|---|
| 1 | 0 | 3 | 2 | 15 | 17 | 17 > 9 → r-- |
| 2 | 0 | 2 | 2 | 11 | 13 | 13 > 9 → r-- |
| 3 | 0 | 1 | 2 | 7 | 9 | found → return **[1, 2]** |

## Complexity

- **Time:** O(n) — each step moves one pointer inward; at most n − 1 steps.
- **Space:** O(1).

## Edge Cases

- Two-element array → the only pair.
- Duplicates (`[1, 1, 3]`, target 2) → `l < r` ensures two distinct positions.
- Negative numbers → ordering still holds.
- **1-based output** — the most common silly bug.

## Follow-ups & Interview Tips

- Contrast with Two Sum (unsorted) → hashing, O(n) space. Here sortedness buys O(1) space.
- **Count all pairs** with sum = target (with duplicates) → on a match, count runs of equal values.
- **Pairs with sum < target** → when `sum < target`, all `r − l` pairs `(l, l+1..r)` qualify at once.
- This is the inner loop of **3Sum / 4Sum**.
- Prove correctness in one sentence (see Intuition) — interviewers ask.

## Related Problems

- [Two Sum](../../../03-hashing/problems/01-two-sum/)
- [3Sum](../04-three-sum/)
- [Two Sum IV - Input is a BST](https://leetcode.com/problems/two-sum-iv-input-is-a-bst/)
- [Pair with given sum in a sorted array (GFG)](https://www.geeksforgeeks.org/problems/pair-with-given-sum-in-a-sorted-array4940/1)
