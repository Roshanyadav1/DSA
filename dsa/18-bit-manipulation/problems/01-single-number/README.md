---
title: Single Number
slug: single-number
difficulty: Easy
order: 1
patterns: [bit-manipulation, xor]
companies: [Amazon, Google, Microsoft, Apple, Airbnb]
leetcode: https://leetcode.com/problems/single-number/
---

## Problem

In a non-empty integer array, every element appears **exactly twice** except for one element that
appears **once**. Find that single element using **linear time** and **constant extra space**.

## Examples

```text
Input:  nums = [2, 2, 1]
Output: 1
```

```text
Input:  nums = [4, 1, 2, 1, 2]
Output: 4
Explanation: 1 and 2 appear twice; 4 appears once.
```

```text
Input:  nums = [-3, 7, 7]
Output: -3
Explanation: Works for negatives too (two's complement bits cancel the same way).
```

## Constraints

- `1 <= nums.length <= 3 * 10^4`
- `-3 * 10^4 <= nums[i] <= 3 * 10^4`
- Every element appears twice except one that appears once.

## Intuition

"Everything appears **twice** except one" + "O(1) space" is the classic XOR signal.

XOR facts:

- `x ^ x = 0` (a number cancels itself)
- `x ^ 0 = x`
- order doesn't matter (commutative + associative)

So XOR of the whole array = XOR of (pairs, each giving 0) and the single number = the single number.

Bit-level view: for each bit position, the paired numbers contribute an **even** count of 1s
(cancelling to 0); only the single number can leave an odd count → that bit is 1 in the answer.

## Approach 1: Brute Force

Options, each failing the O(1)-space requirement or the O(n)-time requirement:

| Idea | Time | Space |
|---|---|---|
| For each element, count occurrences with an inner loop | O(n²) | O(1) |
| Sort, then scan pairs `(0,1), (2,3), …` for a mismatch | O(n log n) | O(1)–O(log n) |
| Hash map of counts, return the key with count 1 | O(n) | O(n) |
| Math: `2 · sum(set) − sum(nums)` | O(n) | O(n) |

## Approach 2: Optimal

1. `result = 0`.
2. For each `x` in `nums`: `result ^= x`.
3. Return `result`.

## Dry Run

`nums = [4, 1, 2, 1, 2]` (binary in 3 bits)

| step | x | x (binary) | result before | result after (binary) | result after |
|---|---|---|---|---|---|
| 1 | 4 | 100 | 000 | 100 | 4 |
| 2 | 1 | 001 | 100 | 101 | 5 |
| 3 | 2 | 010 | 101 | 111 | 7 |
| 4 | 1 | 001 | 111 | 110 | 6 |
| 5 | 2 | 010 | 110 | 100 | **4** |

The 1s and 2s toggle their bits on then off again; only 4's bit remains.

## Complexity

- **Time:** `O(n)` — one pass, one XOR per element.
- **Space:** `O(1)` — a single integer.

## Edge Cases

- Single-element array → that element.
- Negative numbers → XOR works on two's-complement bits identically.
- The single number is 0 → result stays 0, correct.
- Unsorted / any order → XOR is order-independent.

## Follow-ups & Interview Tips

- **Single Number II** (others appear 3 times): count each of the 32 bits, keep `count % 3`;
  or the `ones/twos` state-machine trick.
- **Single Number III** (two singles): `d = XOR all = a ^ b`; `low = d & -d` (a bit where they
  differ, cast to unsigned/long long to avoid `INT_MIN` overflow); XOR the two groups split by `low`.
- **Missing Number** (0..n with one missing): XOR all indices and values.
- **Find the duplicate when everything else is unique?** XOR alone doesn't work — use Floyd's cycle
  detection or counting.
- Show the bit table in your explanation; it makes the cancellation visual.

## Related Problems

- [Single Number II](https://leetcode.com/problems/single-number-ii/)
- [Single Number III](https://leetcode.com/problems/single-number-iii/)
- [Missing Number](https://leetcode.com/problems/missing-number/)
- [Find the Difference](https://leetcode.com/problems/find-the-difference/)
