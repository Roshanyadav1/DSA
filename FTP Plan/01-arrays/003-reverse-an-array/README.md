---
title: "Reverse an array"
number: 3
slug: 003-reverse-an-array
level: Basic
visualizer: reverse-array
difficulty: Easy
patterns: [two-pointers, in-place]
link: https://www.geeksforgeeks.org/problems/reverse-an-array/1
---

## Problem

Given an array `arr` of `n` integers, reverse it **in place**, so the first element becomes the last,
the second becomes the second-to-last, and so on.

- **Input:** an integer array `arr`.
- **Output:** the same array, reversed (no new array).

## Example

```text
Input:  arr = [1, 2, 3, 4, 5]
Output: [5, 4, 3, 2, 1]

Input:  arr = [10, 20, 30, 40]
Output: [40, 30, 20, 10]
```

## Approach

**Intuition:** in the reversed array, index `i` holds what used to be at `n-1-i`. Those two positions
simply trade places. So pair up the outermost elements, swap them, and move inward. Once the two
pointers meet, every pair has been swapped exactly once.

Brute force: copy into a new array backwards, O(n) time but O(n) extra space.

Optimal (two pointers, in place):

1. Set `l = 0`, `r = n - 1`.
2. While `l < r`: swap `arr[l]` and `arr[r]`, then `l++`, `r--`.
3. Stop when the pointers meet or cross; the middle element (odd `n`) stays put.

## Dry Run

`arr = [1, 2, 3, 4, 5]`

| step | l | r | swap          | array after      |
|------|---|---|---------------|------------------|
| 1    | 0 | 4 | 1 ↔ 5         | [5, 2, 3, 4, 1]  |
| 2    | 1 | 3 | 2 ↔ 4         | [5, 4, 3, 2, 1]  |
| 3    | 2 | 2 | stop (l == r) | [5, 4, 3, 2, 1]  |

## Complexity

- **Time:** O(n), there are `n/2` swaps.
- **Space:** O(1), only two indices.

## Edge Cases

- Empty array or one element: the loop never runs; nothing changes.
- Even length: the pointers cross without ever being equal; still correct.
- Odd length: the middle element is never touched.
- Use `while (l < r)`, not `l <= r`; swapping an element with itself is harmless but pointless.

## Tips & Tricks

- "Reverse", "palindrome", "mirror" means **two pointers from both ends** moving inward.
- `std::reverse(arr.begin(), arr.end())` does exactly this; interviewers want the manual version.
- Reversing a *sub-range* `[l, r]` is a building block for rotation (#11) and next permutation.
- If you write `r = n` instead of `n - 1`, you read out of bounds; a classic off-by-one.
- The recursive version (`swap ends, recurse on the inside`) uses O(n) stack; prefer the loop.

## Interview Follow-ups

- Rotate an array by `k` using three reversals (#11).
- Reverse only the sub-array between indices `l` and `r`.
- Reverse in groups of size `k`.
- Reverse a string's words in place (reverse all, then reverse each word).
