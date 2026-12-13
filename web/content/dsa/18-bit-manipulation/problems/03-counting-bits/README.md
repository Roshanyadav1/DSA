---
title: Counting Bits
slug: counting-bits
difficulty: Easy
order: 3
patterns: [bit-manipulation, dynamic-programming]
companies: [Amazon, Adobe, Microsoft, Apple]
leetcode: https://leetcode.com/problems/counting-bits/
---

## Problem

Given an integer `n`, return an array `ans` of length `n + 1` where `ans[i]` is the number of 1s
in the binary representation of `i`, for every `0 <= i <= n`.

## Examples

```text
Input:  n = 2
Output: [0, 1, 1]
Explanation: 0 = 0, 1 = 1, 2 = 10
```

```text
Input:  n = 5
Output: [0, 1, 1, 2, 1, 2]
Explanation: 0 = 0, 1 = 1, 2 = 10, 3 = 11, 4 = 100, 5 = 101
```

```text
Input:  n = 0
Output: [0]
```

## Constraints

- `0 <= n <= 10^5`
- Follow-up: do it in `O(n)` in a single pass, without `__builtin_popcount`.

## Intuition

Counting each number separately costs `O(log i)` each. But neighbouring numbers share most of
their bits — reuse previous answers (**DP on bits**).

Look at `i >> 1` (drop the last bit):

```
i     = 1 0 1 1   (11)
i >> 1 = 1 0 1    (5)   → same bits except the last one
last bit = i & 1 = 1
```

So `bits(i) = bits(i >> 1) + (i & 1)`, and `i >> 1 < i` is already computed.

Alternative recurrence: `bits(i) = bits(i & (i - 1)) + 1` (remove the lowest set bit — a
smaller number — and add one back).

| DP step | Answer |
|---|---|
| State | `dp[i]` = number of 1-bits in `i` |
| Transition | `dp[i] = dp[i >> 1] + (i & 1)` |
| Base case | `dp[0] = 0` |
| Order | `i = 1 .. n` (`i >> 1` is always smaller) |

## Approach 1: Brute Force

For every `i` from 0 to `n`, count its bits with Kernighan's loop (or `__builtin_popcount`).

- Time: `O(n log n)` (each number has at most `log₂ n + 1` bits).
- Space: `O(1)` extra besides the output.

## Approach 2: Optimal

1. `ans` of size `n + 1`, `ans[0] = 0`.
2. For `i = 1..n`: `ans[i] = ans[i >> 1] + (i & 1)`.
3. Return `ans`.

(Equivalent: `ans[i] = ans[i & (i - 1)] + 1`.)

## Dry Run

`n = 5`

| i | binary | i >> 1 | ans[i >> 1] | i & 1 | ans[i] | ans so far |
|---|---|---|---|---|---|---|
| 0 | 000 | – | – | – | 0 (base) | [0] |
| 1 | 001 | 0 | 0 | 1 | 1 | [0, 1] |
| 2 | 010 | 1 | 1 | 0 | 1 | [0, 1, 1] |
| 3 | 011 | 1 | 1 | 1 | 2 | [0, 1, 1, 2] |
| 4 | 100 | 2 | 1 | 0 | 1 | [0, 1, 1, 2, 1] |
| 5 | 101 | 2 | 1 | 1 | 2 | [0, 1, 1, 2, 1, **2**] |

## Complexity

- **Time:** `O(n)` — one O(1) step per number.
- **Space:** `O(1)` extra; the `O(n)` output array is required by the problem.

## Edge Cases

- `n = 0` → `[0]` (loop doesn't run).
- `n = 1` → `[0, 1]`.
- Powers of two always give 1; `2^k − 1` gives `k`.

## Follow-ups & Interview Tips

- Explain **why** `i >> 1` is the right subproblem — "same bits minus the last one" — that's the
  insight being tested.
- Mention the three recurrences: `i >> 1`, `i & (i-1)`, and "offset by the highest power of two"
  (`dp[i] = dp[i - msb] + 1`).
- **Total set bits from 1 to n** (GFG) — sum this array, or use the per-bit periodic pattern for
  `O(log n)`.
- Ties DP and bit manipulation together — a nice bridge between topics 15 and 18.

## Related Problems

- [Number of 1 Bits](../02-number-of-1-bits/)
- [Count Total Set Bits (GFG)](https://www.geeksforgeeks.org/problems/count-total-set-bits-1587115620/1)
- [Sort Integers by The Number of 1 Bits](https://leetcode.com/problems/sort-integers-by-the-number-of-1-bits/)
- [Prime Number of Set Bits in Binary Representation](https://leetcode.com/problems/prime-number-of-set-bits-in-binary-representation/)
