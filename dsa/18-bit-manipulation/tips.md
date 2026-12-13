---
title: Bit Manipulation – Tips & Tricks
type: tips
---

## Tips & Tricks

1. **XOR cancels pairs.** `a ^ a = 0` and `a ^ 0 = a`. XOR all elements to find the one that appears once.
2. **Drop the lowest set bit.** `n & (n - 1)`. Counting how many times you can do this gives the number of set bits (Brian Kernighan).
3. **Power of two.** `n > 0 && (n & (n - 1)) == 0`.
4. **Lowest set bit.** `n & -n`.
5. **Check / set / clear / toggle bit i.** Check: `(n >> i) & 1`. Set: `n | (1 << i)`. Clear: `n & ~(1 << i)`. Toggle: `n ^ (1 << i)`.
6. **Counting bits DP.** `bits[i] = bits[i >> 1] + (i & 1)`.
7. **Use builtins.** `__builtin_popcount(x)`, `__builtin_ctz(x)` (trailing zeros), `__builtin_clz(x)`. Use `1LL << i` when i ≥ 31.

> 💡 See also: [General problem-solving tips](../../guides/TIPS_AND_TRICKS.md)
