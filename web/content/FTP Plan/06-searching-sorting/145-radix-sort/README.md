---
title: "Radix sort"
number: 145
slug: 145-radix-sort
level: Core
difficulty: Medium
patterns: [sorting, counting]
link: https://leetcode.com/problems/maximum-gap/
---

## Problem

Sort an array of **non-negative** integers in linear time (for a fixed number of digits) using
LSD radix sort: sort by the ones digit, then the tens digit, then the hundreds digit, and so on,
using a **stable** counting sort for each digit.

- Input: `vector<int>& arr` (values ≥ 0)
- Output: the array sorted ascending

## Example

```text
Input:  arr = [170,45,75,90,802,24,2,66]
Output: [2,24,45,66,75,90,170,802]
```

## Approach

Sort by the **least** significant digit first and use a **stable** sort each pass. After the pass
for digit `d`, the numbers are ordered by their last `d` digits. Stability means ties on the
current digit keep the order from the previous passes. After the most significant digit, the
array is fully sorted. Each pass is a counting sort over only 10 buckets.
Brute force: comparison sort, O(n log n).

1. `mx = max(arr)`. For `exp = 1, 10, 100, ...` while `mx / exp > 0`:
2. Count the digits `(x / exp) % 10` into `count[10]`, then prefix-sum.
3. Place the elements **right to left** into `out` (stable), then copy back.

## Dry Run

`[170,45,75,90,802,24,2,66]`

| pass | digit | array after the pass |
|------|-------|----------------------|
| 1 | ones | [170,90,802,2,24,45,75,66] |
| 2 | tens | [802,2,24,45,66,170,75,90] |
| 3 | hundreds | [2,24,45,66,75,90,170,802] |

Notice that in pass 2, `802` and `2` both have tens digit 0 and keep their pass-1 order.

## Complexity

- **Time:** O(d · (n + b)), where d = number of digits of the max and b = 10 (the base). For 32-bit ints, d is a constant, so this is effectively O(n).
- **Space:** O(n + b). The output buffer and the counts.

## Edge Cases

- Single-digit numbers: one pass.
- Zeros, including an all-zero array (`mx = 0` means no passes, which is still correct).
- Negative numbers are not handled directly (see the follow-ups).
- Empty array.

## Tips & Tricks

- LSD (least significant digit first) + stable digit sort is the whole algorithm. MSD radix is the recursive variant used for strings.
- The inner counting sort **must** be stable. Place right to left.
- Use radix sort when n is large and keys are bounded integers or fixed-length strings.
- Base 256 (sorting byte by byte) gives 4 passes for 32-bit ints and is faster in practice.
- Mistake: computing the digit as `x % (exp * 10)` instead of `(x / exp) % 10`.

## Interview Follow-ups

- Maximum Gap (LeetCode 164) requires O(n), which you can get with radix sort or buckets.
- Handle negatives: radix-sort them separately (by absolute value, then reverse) or add an offset.
- Sort strings of equal length (LSD over characters).
- Radix vs counting sort: when is each better? (Range k vs digits d.)
