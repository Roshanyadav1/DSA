---
title: Foundations – Tips & Tricks
type: tips
---

## Tips & Tricks

1. **Estimate before you code.** Look at `n` and pick the target complexity first (10⁵ → O(n log n)). See the [constraints table](../../guides/TIPS_AND_TRICKS.md).
2. **Count loops, not lines.** Two nested loops over n are O(n²). A loop that halves `n` each step is O(log n). Recursion is (number of calls) × (work per call).
3. **Use `long long` by default for sums/products.** `int` overflows past ~2.1×10⁹. 10⁵ × 10⁵ already overflows.
4. **Digits trick.** `n % 10` gives the last digit, `n /= 10` drops it. The number of digits is `floor(log10(n)) + 1`.
5. **Prime check.** Loop only while `i * i <= n`, giving O(√n). For many queries use the Sieve of Eratosthenes.
6. **GCD.** `gcd(a, b) = gcd(b, a % b)`, and `lcm = a / gcd(a,b) * b` (divide first to avoid overflow). C++17 has `std::gcd`.
7. **Recursion = base case + smaller problem.** Write the base case first. Then trust that the recursive call works (the "leap of faith").

> 💡 See also: [General problem-solving tips](../../guides/TIPS_AND_TRICKS.md)
