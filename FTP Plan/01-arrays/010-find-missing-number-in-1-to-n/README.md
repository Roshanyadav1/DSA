---
title: "Find missing number in 1 to n"
number: 10
slug: 010-find-missing-number-in-1-to-n
level: Basic
difficulty: Easy
patterns: [math, bit-manipulation]
link: https://www.geeksforgeeks.org/problems/missing-number-in-array1416/1
---

## Problem

You are given `n` and an array of `n - 1` **distinct** integers, each in the range `1..n`. Exactly
one number from `1..n` is missing. Return it.

- **Input:** `n` and an array `arr` of size `n - 1`.
- **Output:** the missing number.

(LeetCode 268 is the same idea with the range `0..n`.)

## Example

```text
Input:  n = 5, arr = [1, 2, 4, 5]
Output: 3

Input:  n = 2, arr = [1]
Output: 2
```

## Approach

**Intuition:** you know exactly what the full set *should* add up to: `1 + 2 + … + n = n(n+1)/2`.
The array has everything except one number, so the shortfall **is** the missing number.

An overflow-free alternative is XOR: `a ^ a = 0` and XOR is order-independent, so XOR-ing
`1..n` together with every array element cancels all the pairs and leaves only the missing value.

Brute force: for each `k` in `1..n`, scan the array for it, O(n²). Better: sort, or mark a boolean
array, O(n log n) / O(n) space.

Optimal (sum formula):

1. `expected = n * (n + 1) / 2` in `long long`.
2. `actual = sum of arr`.
3. Return `expected - actual`.

XOR variant: `x = 0`; XOR in every `i` from `1..n` and every `arr[j]`; return `x`.

## Dry Run

`n = 5, arr = [1, 2, 4, 5]`, `expected = 5·6/2 = 15`

| i | arr[i] | actual sum |
|---|--------|------------|
| 0 | 1      | 1          |
| 1 | 2      | 3          |
| 2 | 4      | 7          |
| 3 | 5      | 12         |

`15 - 12 = 3`. XOR check: `(1^2^3^4^5) ^ (1^2^4^5) = 3`.

## Complexity

- **Time:** O(n), one pass over the array.
- **Space:** O(1), a couple of variables.

## Edge Cases

- Missing number is `n` (the last one): `[1]` with `n = 2` gives `2`.
- Missing number is `1`: `[2, 3]` with `n = 3` gives `1`.
- Large `n` (about `1e5` or more): `n*(n+1)/2` overflows `int`, so use `long long` or the XOR method.
- Unsorted input: neither method cares about order.

## Tips & Tricks

- "Numbers in range `1..n`, one missing / one extra" means **sum formula or XOR** first.
- XOR has no overflow risk; mention it as the safer variant.
- If values are `1..n` and you may modify the array, "cyclic sort" / index marking also works.
- Read the range carefully: `0..n` vs `1..n` changes the formula.

## Interview Follow-ups

- One number missing **and** one repeated (sum and sum-of-squares, or XOR partition).
- Two numbers missing (XOR, then split by a set bit).
- First missing **positive** in an unsorted array with arbitrary values (LeetCode 41, cyclic sort).
- Missing number in a **sorted** array in O(log n) (binary search on `arr[i] == i + 1`).
