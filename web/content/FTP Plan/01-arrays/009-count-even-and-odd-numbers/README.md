---
title: "Count even and odd numbers"
number: 9
slug: 009-count-even-and-odd-numbers
level: Basic
difficulty: Easy
patterns: [linear-scan, counting]
link: https://www.geeksforgeeks.org/problems/count-even-and-odd-elements/1
---

## Problem

Given an array `arr` of `n` integers, count how many elements are **even** and how many are **odd**.

- **Input:** an integer array `arr`.
- **Output:** two integers: `evenCount` and `oddCount`.

## Example

```text
Input:  arr = [2, 3, 4, 5, 6]
Output: even = 3, odd = 2

Input:  arr = [-3, -2, 0, 7]
Output: even = 2, odd = 2   (0 and -2 are even)
```

## Approach

**Intuition:** a number is even exactly when its lowest bit is `0`. Each element is classified
independently, so a single pass with two counters is enough. Since `even + odd = n`, you only really
need one counter.

Steps:

1. `even = 0`.
2. For each `x`: if `(x & 1) == 0`, `even++`.
3. `odd = n - even`.

Why `x & 1` instead of `x % 2 == 1`? In C++, `-3 % 2` is `-1`, so `x % 2 == 1` **misses negative odd
numbers**. `x % 2 != 0` and `x & 1` are both correct for negatives (two's complement).

## Dry Run

`arr = [2, 3, 4, 5, 6]`

| x | x & 1 | even | odd (so far) |
|---|-------|------|--------------|
| 2 | 0     | 1    | 0            |
| 3 | 1     | 1    | 1            |
| 4 | 0     | 2    | 1            |
| 5 | 1     | 2    | 2            |
| 6 | 0     | 3    | 2            |

## Complexity

- **Time:** O(n), one O(1) check per element.
- **Space:** O(1), two counters.

## Edge Cases

- `0` is even.
- Negative odd numbers: `x % 2 == 1` is false for `-3`; use `x % 2 != 0` or `x & 1`.
- Empty array: both counts are `0`.
- All even / all odd: one counter equals `n`.

## Tips & Tricks

- Parity check: `x & 1` is the fastest and safe for negatives.
- Know the C++ rule: the sign of `a % b` follows `a`.
- Counting by a property is a one-pass, constant-space job; no map needed for two buckets.
- The same idea partitions the array (evens first, odds after) with two pointers.

## Interview Follow-ups

- Segregate even and odd numbers in place (two pointers, like #12/#19).
- Sort the array by parity while keeping relative order (stable partition).
- Count subarrays with exactly `k` odd numbers (prefix counts + hashing).
- Sum of even and odd positioned elements separately.
