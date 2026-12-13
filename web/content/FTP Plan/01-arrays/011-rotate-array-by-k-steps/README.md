---
title: "Rotate array by k steps"
number: 11
slug: 011-rotate-array-by-k-steps
level: Intermediate
visualizer: rotate-array
related: dsa/01-arrays/problems/05-rotate-array
difficulty: Medium
patterns: [reversal, in-place]
link: https://leetcode.com/problems/rotate-array/
---

> 📖 Full deep-dive with more approaches: [Rotate Array](../../../dsa/01-arrays/problems/05-rotate-array/)

## Problem

Given an array `nums` of size `n` and an integer `k >= 0`, rotate the array to the **right** by `k`
steps, in place. Each step moves the last element to the front.

- Input: `nums`, `k`
- Output: the same array, rotated

## Example

```text
Input:  nums = [1, 2, 3, 4, 5, 6, 7], k = 3
Output: [5, 6, 7, 1, 2, 3, 4]

Input:  nums = [1, 2], k = 5   (5 % 2 = 1)
Output: [2, 1]
```

## Approach

Brute force: rotate by one step `k` times, O(n·k) time. Or copy into `res[(i + k) % n]`, O(n) extra space.

Intuition: a right rotation by `k` turns `[A | B]` (where `B` is the last `k` elements) into `[B | A]`.
Reversing the whole array gives `[B' | A']`, each block reversed; reversing each block again restores
their internal order.

1. `k %= n` (rotating by `n` changes nothing).
2. Reverse the whole array.
3. Reverse the first `k` elements.
4. Reverse the remaining `n - k` elements.

## Dry Run

`nums = [1,2,3,4,5,6,7]`, `k = 3`

| step | operation | array |
|---|---|---|
| 0 | start | [1,2,3,4,5,6,7] |
| 1 | reverse all | [7,6,5,4,3,2,1] |
| 2 | reverse [0..2] | [5,6,7,4,3,2,1] |
| 3 | reverse [3..6] | **[5,6,7,1,2,3,4]** |

## Complexity

- Time: **O(n)**, since every element is swapped at most twice.
- Space: **O(1)**, because the reversals happen in place.

## Edge Cases

- `k >= n`: reduce with `k %= n`.
- `k == 0` or `k == n`: the array is unchanged.
- `n == 1` or an empty array: nothing to do (guard before `%` to avoid dividing by zero).
- Negative values in the array do not matter.

## Tips & Tricks

- Signal: "rotate in place with O(1) space" almost always means the **three reversals** trick.
- Memory hook: right rotation = reverse all, then reverse the two parts.
- Left rotation by `k` = reverse first `k`, reverse rest, reverse all (or right-rotate by `n - k`).
- Common mistake: forgetting `k %= n`, which makes `reverse(0, k-1)` go out of bounds.

## Interview Follow-ups

- Rotate left instead of right.
- Do it with the cyclic-replacement (juggling / GCD) method.
- Search in a rotated sorted array (binary search).
- Rotate a 2D matrix by 90 degrees.
