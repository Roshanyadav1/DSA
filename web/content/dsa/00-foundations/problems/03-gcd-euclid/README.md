---
title: GCD (Euclidean Algorithm)
slug: gcd-euclid
difficulty: Easy
order: 3
patterns: [math, recursion, euclid]
companies: [Amazon, Adobe, TCS, Infosys]
leetcode: https://www.geeksforgeeks.org/problems/gcd-of-two-numbers3459/1
---

## Problem

Given two non-negative integers `a` and `b` (not both zero), return their **greatest common
divisor** — the largest integer that divides both. Also compute the **LCM** (least common multiple).

## Examples

```text
Input:  a = 48, b = 18
Output: gcd = 6, lcm = 144
Explanation: divisors of 48 = {1,2,3,4,6,8,12,16,24,48}; of 18 = {1,2,3,6,9,18}; largest common = 6.
lcm = 48 * 18 / 6 = 144.
```

```text
Input:  a = 7, b = 13
Output: gcd = 1, lcm = 91
Explanation: 7 and 13 are coprime.
```

```text
Input:  a = 0, b = 5
Output: gcd = 5
Explanation: every number divides 0, so gcd(0, b) = b.
```

## Constraints

- `0 ≤ a, b ≤ 10⁹`, not both zero.

## Intuition

Key fact: **any common divisor of `a` and `b` also divides `a - b`** (and therefore `a % b`, which
is `a` minus some multiple of `b`). So

```
gcd(a, b) = gcd(b, a % b),     gcd(a, 0) = a
```

The numbers shrink very fast — the remainder at least halves every two steps — so it runs in
O(log min(a, b)).

Geometric picture: tile a 48×18 rectangle with the biggest possible squares.

```
+------------------+------------------+------------+
|      18x18       |      18x18       |  12 x 18   |  48 = 2*18 + 12
+------------------+------------------+------------+
  then tile 18x12 -> one 12x12 square + 6x12 strip -> two 6x6 squares fit exactly -> gcd = 6
```

## Approach 1: Brute Force

Try every `d` from `min(a, b)` down to 1; return the first one dividing both. O(min(a, b)) —
10⁹ in the worst case, too slow.

## Approach 2: Optimal

1. While `b != 0`: `(a, b) = (b, a % b)`.
2. Return `a`.
3. `lcm(a, b) = a / gcd(a, b) * b` — **divide first** to avoid overflow, and use `long long`.

Recursive form: `gcd(a, b) = b == 0 ? a : gcd(b, a % b)`. C++17 also has `std::gcd` / `std::lcm`
in `<numeric>`.

## Dry Run

`a = 48, b = 18`

| Step | a | b | a % b | next (a, b) |
|---|---|---|---|---|
| 1 | 48 | 18 | 12 | (18, 12) |
| 2 | 18 | 12 | 6 | (12, 6) |
| 3 | 12 | 6 | 0 | (6, 0) |
| 4 | 6 | 0 | — | stop → **gcd = 6** |

LCM = 48 / 6 × 18 = 8 × 18 = **144**.

## Complexity

- **Time:** O(log min(a, b)). Lamé's theorem: the worst case is consecutive Fibonacci numbers, and
  the step count is proportional to the number of digits.
- **Space:** O(1) iterative; O(log min(a, b)) for the recursive version's call stack.

## Edge Cases

- One input is 0 → answer is the other number.
- `a < b` → first iteration swaps them automatically (`a % b = a`).
- LCM overflow → `a * b` can reach 10¹⁸; compute `a / g * b` in `long long`.

## Follow-ups & Interview Tips

- **GCD of an array:** fold: `g = gcd(g, x)` for every element; early-exit when `g == 1`.
- **Extended Euclid** finds `x, y` with `ax + by = gcd(a, b)` — used for modular inverses.
- Fraction simplification, "water jug" problems, and string GCD all reduce to this.

## Related Problems

- [Find Greatest Common Divisor of Array](https://leetcode.com/problems/find-greatest-common-divisor-of-array/)
- [Greatest Common Divisor of Strings](https://leetcode.com/problems/greatest-common-divisor-of-strings/)
- [Water and Jug Problem](https://leetcode.com/problems/water-and-jug-problem/)
- [Check Prime](../02-check-prime/)
