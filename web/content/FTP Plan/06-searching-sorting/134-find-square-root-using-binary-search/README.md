---
title: "Find square root using binary search"
number: 134
slug: 134-find-square-root-using-binary-search
level: Core
difficulty: Easy
patterns: [binary-search, binary-search-on-answer]
link: https://leetcode.com/problems/sqrtx/
---

## Problem

Given a non-negative integer `x`, return `floor(sqrt(x))` without using `sqrt` or `pow`.

- Input: `int x` (0 ≤ x ≤ 2³¹ − 1)
- Output: the largest integer `r` with `r * r <= x`

## Example

```text
Input:  x = 8
Output: 2      (2*2 = 4 <= 8, 3*3 = 9 > 8)

Input:  x = 16
Output: 4
```

## Approach

The predicate `r * r <= x` is **monotonic**: it is true for 0, 1, …, r and false after that.
Whenever a yes/no question flips exactly once, you can binary search for the last "yes".
Brute force: try r = 0, 1, 2, … until `r*r > x`, which is O(√x).

1. Search `r` in `[0, x]` (or `[0, 46341]`, since 46341² > 2³¹).
2. `mid = lo + (hi - lo) / 2`. Compute `mid * mid` in `long long` to avoid overflow.
3. If `mid*mid <= x`: mid is a valid answer, so record `ans = mid` and try bigger (`lo = mid + 1`).
4. Otherwise it is too big: `hi = mid - 1`.
5. Return `ans`.

## Dry Run

`x = 8`

| lo | hi | mid | mid² | ans | action |
|----|----|-----|------|-----|--------|
| 0 | 8 | 4 | 16 | 0 | 16 > 8, so hi = 3 |
| 0 | 3 | 1 | 1 | 1 | 1 <= 8, so lo = 2 |
| 2 | 3 | 2 | 4 | 2 | 4 <= 8, so lo = 3 |
| 3 | 3 | 3 | 9 | 2 | 9 > 8, so hi = 2 (stop) |

Answer: **2**.

## Complexity

- **Time:** O(log x). The range halves each step.
- **Space:** O(1).

## Edge Cases

- `x = 0` gives 0, and `x = 1` gives 1.
- Perfect squares (16 gives 4) vs non-squares (15 gives 3).
- `x = INT_MAX`: `mid * mid` overflows `int`, so use `long long`.

## Tips & Tricks

- This is the simplest example of **binary search on the answer**: search over possible outputs, not over indices.
- Template: "largest value where predicate is true", so record `ans` and move `lo` up.
- Common bug: `int` overflow in `mid * mid`. Alternatively compare `mid <= x / mid`.
- Newton's method (`r = (r + x/r) / 2`) also works and converges faster, but binary search is easier to defend in an interview.

## Interview Follow-ups

- Return the square root to `p` decimal places (binary search on doubles, or add digits step by step).
- Integer cube root / n-th root of a number.
- Valid Perfect Square (LeetCode 367).
- Handle `x` up to 10¹⁸ (use `unsigned long long` or division in the comparison).
