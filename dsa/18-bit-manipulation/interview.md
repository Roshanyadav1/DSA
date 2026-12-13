---
title: Bit Manipulation – Interview Questions
type: interview
---

## Conceptual Questions

### Q1. What does `x & (x - 1)` do and why?

It clears the **lowest set bit** of `x`. Subtracting 1 turns the lowest 1 into 0 and every 0
below it into 1; ANDing with the original wipes out that region while higher bits are unchanged.
Used for counting set bits (Kernighan) and checking powers of two.

### Q2. How do you check whether a number is a power of two?

`n > 0 && (n & (n - 1)) == 0`. A power of two has exactly one set bit, so removing the lowest set
bit leaves 0. The `n > 0` guard rejects 0 and negatives (`INT_MIN` would otherwise pass).

### Q3. Why does XOR find the single non-duplicated number?

XOR is commutative and associative, `x ^ x = 0` and `x ^ 0 = x`. XORing the whole array pairs
up equal values (each pair becomes 0) and leaves only the unique value. `O(n)` time, `O(1)` space.

### Q4. How is a negative number stored? What is two's complement?

`-x` is stored as `~x + 1`. The top bit acts as a sign bit (weight `-2^31` for 32-bit). It makes
addition/subtraction identical for signed and unsigned numbers in hardware and gives a single
representation of zero. Range of `int32`: `[-2^31, 2^31 - 1]`.

### Q5. What's the difference between `>>` on signed vs unsigned integers?

On `unsigned`, `>>` is a **logical** shift (fills with 0). On a negative signed integer it is
(in practice, and guaranteed since C++20) an **arithmetic** shift (fills with the sign bit), so
`-8 >> 1 == -4`. Use `unsigned` when you want to treat the value as raw bits, e.g. counting bits
of a negative number.

### Q6. What does `x & -x` give?

The value of the lowest set bit alone (e.g. `12 & -12 = 4`). Used in Fenwick trees (BIT) and in
Single Number III to find a bit where two unique numbers differ.

### Q7. How do you count set bits? Compare methods.

(1) Loop over all 32 bits — `O(32)`. (2) Kernighan `x &= x - 1` — `O(number of set bits)`.
(3) `__builtin_popcount` — hardware instruction, `O(1)`. (4) Lookup table of 8/16-bit chunks.
For many numbers 0..n, DP `dp[i] = dp[i >> 1] + (i & 1)` gives all counts in `O(n)`.

### Q8. How can bitmasks represent subsets? Limits?

Bit `i` = 1 means element `i` is in the subset. All subsets of `n` elements are the integers
`0 .. 2^n - 1`. Union = `|`, intersection = `&`, difference = `a & ~b`, membership = `(m >> i) & 1`.
Practical only for `n ≤ ~20–25` because there are `2^n` masks.

### Q9. How do you add two integers without `+`?

`sum = a ^ b` (add without carry), `carry = (a & b) << 1`. Repeat with `a = sum, b = carry` until
`carry == 0`. In C++ do the shift on `unsigned` to avoid UB with negative numbers.

### Q10. How do you swap two variables without a temp? Should you?

`a ^= b; b ^= a; a ^= b;`. It fails if `a` and `b` are the **same memory location** (both become 0)
and is not faster on modern CPUs. Mention it as a trick, but prefer `std::swap`.

### Q11. What is bitmask DP?

DP whose state includes a mask of "which items are used/visited", e.g. TSP `dp[mask][last]`.
Complexity is typically `O(2^n · n²)`, feasible for `n ≤ 16–20`.

## Coding Questions Asked Frequently

| Problem | Companies | Key idea |
|---|---|---|
| Single Number / II / III | Amazon, Google, Microsoft | XOR; per-bit mod 3; split by lowest differing bit |
| Number of 1 Bits | Apple, Microsoft, Amazon | Kernighan's trick |
| Counting Bits | Amazon, Adobe | `dp[i] = dp[i >> 1] + (i & 1)` |
| Missing Number | Amazon, Microsoft, Meta | XOR indices with values |
| Reverse Bits | Apple, Airbnb | Build result bit by bit |
| Sum of Two Integers | Meta, Amazon | XOR = sum, AND<<1 = carry |
| Power of Two | Google, Amazon | `n > 0 && !(n & (n-1))` |
| Subsets (bitmask) | Meta, Amazon | Iterate masks `0..2^n-1` |

## How to Talk Through It

1. **Write a few numbers in binary** on the board before explaining a trick — e.g. show
   `12 = 1100`, `11 = 1011`, `12 & 11 = 1000`. It makes the idea obvious.
2. **Name the property you rely on**: "XOR is self-inverse", "x & (x-1) drops the lowest set bit".
3. **Mention signed/unsigned and overflow** (`1 << 31`, negative right shift) — shows maturity.
4. **Give complexities as O(1)/O(32)/O(log n)** and clarify that "32" is a fixed word size.
5. **Offer the straightforward alternative** (hash map, loop) first if the trick isn't obvious,
   then optimise — interviewers value the progression.
