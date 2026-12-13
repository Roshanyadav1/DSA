---
title: Power of Two
slug: power-of-two
difficulty: Easy
order: 4
patterns: [bit-manipulation, math]
companies: [Google, Amazon, Apple, Microsoft]
leetcode: https://leetcode.com/problems/power-of-two/
---

## Problem

Given an integer `n`, return `true` if it is a power of two — i.e. `n == 2^x` for some integer
`x >= 0` — otherwise `false`.

## Examples

```text
Input:  n = 1
Output: true
Explanation: 2^0 = 1
```

```text
Input:  n = 16
Output: true
Explanation: 2^4 = 16 = 10000₂
```

```text
Input:  n = 3
Output: false
Explanation: 3 = 11₂ has two set bits.
```

## Constraints

- `-2^31 <= n <= 2^31 - 1`
- Follow-up: solve it without loops or recursion.

## Intuition

In binary, powers of two look like `1`, `10`, `100`, `1000`, … — **exactly one set bit**.

`n & (n - 1)` removes the lowest set bit. If `n` had exactly one set bit, the result is 0.

```
n     = 0001 0000   (16)
n - 1 = 0000 1111   (15)
n & (n-1) = 0000 0000  → power of two ✓

n     = 0001 0100   (20)
n - 1 = 0001 0011
n & (n-1) = 0001 0000  ≠ 0 → not a power of two ✗
```

Zero and negatives are never powers of two, so we also need `n > 0`.

## Approach 1: Brute Force

Repeatedly divide by 2 while even:

```cpp
if (n <= 0) return false;
while (n % 2 == 0) n /= 2;
return n == 1;
```

- Time `O(log n)` (at most 31 divisions), space `O(1)`.
- Or: loop `p = 1, 2, 4, …` up to `2^30` and compare (watch overflow — use `long long`).

## Approach 2: Optimal

1. If `n <= 0` → `false`.
2. Return `(n & (n - 1)) == 0`.

Alternatives, all `O(1)`:

- `n > 0 && (n & -n) == n` — the lowest set bit is the only set bit.
- `n > 0 && __builtin_popcount(n) == 1`.
- `n > 0 && (1 << 30) % n == 0` — `2^30` is the largest power of two in `int`, and its only
  divisors are powers of two.

## Dry Run

| n | binary | n > 0? | n − 1 (binary) | n & (n − 1) | result |
|---|---|---|---|---|---|
| 1 | 0001 | yes | 0000 | 0000 | **true** |
| 16 | 10000 | yes | 01111 | 00000 | **true** |
| 3 | 0011 | yes | 0010 | 0010 | **false** |
| 0 | 0000 | **no** | – | – | **false** |
| −16 | 1…110000 | **no** | – | – | **false** |

## Complexity

- **Time:** `O(1)` — one subtraction, one AND, one compare.
- **Space:** `O(1)`.

## Edge Cases

- `n = 0` → false. Without the `n > 0` check, `0 & -1 = 0` would wrongly return true.
- `n = INT_MIN = -2^31` → binary `1000…0` has one set bit! `n > 0` rejects it. Also `n - 1`
  would overflow — the short-circuit `&&` means it's never evaluated.
- `n = 1` → `2^0`, true.
- `n = 2^30` → largest power of two in `int`, true.

## Follow-ups & Interview Tips

- **Power of Four:** power of two **and** the bit is at an even position:
  `n > 0 && !(n & (n-1)) && (n & 0x55555555)`.
- **Power of Three:** no bit trick; use `1162261467 % n == 0` (`3^19`, largest in `int`) for `n > 0`.
- **Next power of two ≥ n:** smear bits right (`n |= n >> 1; n |= n >> 2; …`) then `+1`.
- Always mention the `n > 0` guard and why — it's the most common bug.

## Related Problems

- [Power of Four](https://leetcode.com/problems/power-of-four/)
- [Power of Three](https://leetcode.com/problems/power-of-three/)
- [Number of 1 Bits](../02-number-of-1-bits/)
- [Reordered Power of 2](https://leetcode.com/problems/reordered-power-of-2/)
