---
title: Number of 1 Bits
slug: number-of-1-bits
difficulty: Easy
order: 2
patterns: [bit-manipulation, brian-kernighan]
companies: [Apple, Microsoft, Amazon, Google]
leetcode: https://leetcode.com/problems/number-of-1-bits/
---

## Problem

Given a positive integer `n`, return the number of **set bits** (1s) in its binary representation
— also called its **Hamming weight**.

## Examples

```text
Input:  n = 11
Output: 3
Explanation: 11 = 1011₂ has three 1s.
```

```text
Input:  n = 128
Output: 1
Explanation: 128 = 1000 0000₂.
```

```text
Input:  n = 2147483645
Output: 30
Explanation: 2147483645 = 0111 1111 1111 1111 1111 1111 1111 1101₂ → 31 low bits, one of them 0.
```

## Constraints

- `1 <= n <= 2^31 - 1`
- Follow-up: if called many times, how would you optimise?

## Intuition

Two ways to look at the bits:

1. **Check every position:** test bit 0, shift right, repeat — always 32 steps.
2. **Jump straight from one 1 to the next:** `n & (n - 1)` deletes the lowest set bit. Count how
   many deletions until `n` becomes 0 — the loop runs once **per set bit**, not per bit position.

```
n     = 1011 0100
n - 1 = 1011 0011
n&n-1 = 1011 0000     ← lowest 1 removed
```

## Approach 1: Brute Force

Check each of the 32 bits:

```cpp
int count = 0;
for (int i = 0; i < 32; i++)
    if ((n >> i) & 1) count++;
```

Or: `while (n) { count += n & 1; n >>= 1; }` (use `unsigned` so negatives would terminate).

- Time `O(32)` = `O(1)` but always 32 iterations (or `log₂ n`).
- Space `O(1)`.

## Approach 2: Optimal

**Brian Kernighan's algorithm:**

1. `count = 0`.
2. While `n != 0`: `n &= (n - 1)` (drop lowest set bit), `count++`.
3. Return `count`.

In production C++: `__builtin_popcount(n)` (or `std::popcount` in C++20) compiles to a single
`POPCNT` instruction on modern CPUs.

**Follow-up (called many times):** precompute a 256-entry table of popcounts for every byte and
sum 4 lookups — `table[n & 255] + table[(n >> 8) & 255] + …`.

## Dry Run

`n = 11` (Example 1)

| iteration | n (binary) | n − 1 (binary) | n & (n − 1) | count |
|---|---|---|---|---|
| start | 1011 | – | – | 0 |
| 1 | 1011 | 1010 | 1010 | 1 |
| 2 | 1010 | 1001 | 1000 | 2 |
| 3 | 1000 | 0111 | 0000 | 3 |
| stop | 0000 | – | – | **3** |

Only 3 iterations (one per set bit) instead of 32.

`n = 128 = 1000 0000` → one iteration → **1**.

## Complexity

| Method | Time | Space |
|---|---|---|
| Check all 32 bits | O(32) | O(1) |
| Shift until zero | O(log n) | O(1) |
| Kernighan | O(k), k = number of set bits ≤ 32 | O(1) |
| `__builtin_popcount` | O(1) (hardware) | O(1) |
| Byte lookup table | O(4) per query | O(256) |

## Edge Cases

- `n = 1` → 1.
- `n = 2^31 − 1` → 31 (all low bits set — Kernighan's worst case).
- Powers of two → 1.
- If the input could be negative (older LeetCode signature used `uint32_t`), cast to `unsigned`
  first; right-shifting a negative `int` never reaches 0 in the shift-based loop.

## Follow-ups & Interview Tips

- **Hamming Distance:** `popcount(x ^ y)`.
- **Counting Bits for all 0..n:** DP in O(n) — see the next problem.
- **Parity (even/odd number of 1s):** XOR-fold: `n ^= n >> 16; n ^= n >> 8; … ; n & 1`.
- Explain why `n & (n - 1)` works with a binary example — interviewers want the reasoning, not
  just the trick.

## Related Problems

- [Counting Bits](../03-counting-bits/)
- [Hamming Distance](https://leetcode.com/problems/hamming-distance/)
- [Total Hamming Distance](https://leetcode.com/problems/total-hamming-distance/)
- [Power of Two](../04-power-of-two/)
- [Reverse Bits](https://leetcode.com/problems/reverse-bits/)
