---
title: "Smallest subarray with sum greater than X"
number: 33
slug: 033-smallest-subarray-with-sum-greater-than-x
level: Advanced
related: dsa/05-sliding-window/problems/03-minimum-size-subarray-sum
difficulty: Medium
patterns: [sliding-window, two-pointers]
link: https://www.geeksforgeeks.org/problems/smallest-subarray-with-sum-greater-than-x5651/1
---

> 📖 Full deep-dive with more approaches: [Minimum Size Subarray Sum](../../../dsa/05-sliding-window/problems/03-minimum-size-subarray-sum/)

## Problem

Given an array of **non-negative** integers `arr` and a number `x`, return the length of the
smallest contiguous subarray whose sum is **strictly greater** than `x`. Return `0` if none exists.
(LeetCode 209 is the same problem with `>=` instead of `>`.)

## Example

```text
Input:  arr = [1, 4, 45, 6, 0, 19], x = 51
Output: 3            ([4, 45, 6] = 55)

Input:  arr = [1, 10, 5, 2, 7], x = 9
Output: 1            ([10])
```

## Approach

**Brute force:** try every start and extend until the sum exceeds `x`, O(n²).

**Intuition:** with non-negative numbers, growing the window never lowers the sum and shrinking it
never raises it. So expand `right` until the sum exceeds `x`, then shrink `left` as long as it still
does, recording the length each time.

1. `left = 0`, `sum = 0`, `best = ∞`.
2. For each `right`: `sum += arr[right]`.
3. While `sum > x`: `best = min(best, right − left + 1)`, `sum -= arr[left++]`.
4. Return `best == ∞ ? 0 : best`.

## Dry Run

`arr = [1, 4, 45, 6, 0, 19]`, `x = 51`

| right | add | sum before shrink | shrink steps | best |
|-------|-----|-------------------|--------------|------|
| 0..2 | 1, 4, 45 | 50 | none | ∞ |
| 3 | 6 | 56 | len 4 → drop 1 (55), len 3 → drop 4 (51) | 3 |
| 4 | 0 | 51 | none | 3 |
| 5 | 19 | 70 | len 4 → drop 45 (25) | 3 |

## Complexity

- **Time:** O(n), since `left` and `right` each move at most `n` times.
- **Space:** O(1).

## Edge Cases

- No subarray exceeds `x` (even the whole array): return `0`.
- A single element already exceeds `x`: answer `1`.
- Zeros in the array: they don't change the sum; the window logic still works.
- Large sums: use `long long`.

## Tips & Tricks

- "Shortest subarray with sum ≥/> target" + **non-negative** numbers → variable sliding window.
- Inner loop is a `while`, not an `if`; you may shrink several times.
- Check `>` vs `>=` carefully: it is the only difference from LC 209.
- With **negative** numbers this breaks; you need prefix sums + a monotonic deque (LC 862).

## Interview Follow-ups

- Allow negative numbers (LC 862, Shortest Subarray with Sum at Least K).
- Return the subarray itself, not only its length.
- O(n log n) version: prefix sums + binary search for each start.
