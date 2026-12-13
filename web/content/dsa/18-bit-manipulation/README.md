---
title: Bit Manipulation
slug: bit-manipulation
order: 18
week: "Week 16"
summary: Work directly on the binary representation of integers with AND, OR, XOR, NOT and shifts to get O(1) tricks, compact sets and elegant solutions to counting and uniqueness problems.
---

## What & Why

Every integer is stored as bits. **Bit manipulation** uses the CPU's native bitwise
instructions to test, set, clear, flip and count those bits — each in a single cycle.

**Analogy:** a row of light switches. An `int` is 32 switches. Bit operations let you check
switch 5, flip switch 3, or turn off the right-most "on" switch — without touching the others.

Why it matters:

- Constant-time tricks: power-of-two check, swap without temp, parity, lowest set bit.
- **XOR** solves "find the unique element" problems in `O(n)` time and `O(1)` space.
- **Bitmasks** represent subsets of ≤ 20–30 items compactly → subset enumeration, bitmask DP.
- Used everywhere in systems: permissions (`chmod 755`), flags, hashing, compression, graphics.

## Core Concepts

### Binary representation

```
13 = 1101₂ = 8 + 4 + 0 + 1
      ││││
bit:  3210      (bit 0 = least significant / right-most)
```

**Two's complement** (how negatives are stored in `int`): `-x = ~x + 1`.

```
 5 = 0000 0101
~5 = 1111 1010
-5 = 1111 1011
```

So in a 32-bit `int`, the top bit is the sign bit; `INT_MIN = 1000…0`.

### The operators

| Operator | Name | Rule per bit | Example (`a=12=1100, b=10=1010`) |
|---|---|---|---|
| `a & b` | AND | 1 if both 1 | `1000` = 8 |
| `a \| b` | OR | 1 if either 1 | `1110` = 14 |
| `a ^ b` | XOR | 1 if different | `0110` = 6 |
| `~a` | NOT | flip every bit | `…11110011` = -13 |
| `a << k` | left shift | multiply by 2ᵏ | `12 << 1` = 24 |
| `a >> k` | right shift | divide by 2ᵏ (floor) | `12 >> 2` = 3 |

### XOR properties (memorise!)

| Property | Meaning |
|---|---|
| `x ^ 0 = x` | 0 is the identity |
| `x ^ x = 0` | a value cancels itself |
| commutative & associative | order doesn't matter |
| ⇒ XOR of a list where everything appears twice except one = that one | Single Number |

### Must-know one-liners

| Trick | Code | Example (x = 12 = 1100) |
|---|---|---|
| Check bit `i` | `(x >> i) & 1` | i=2 → 1 |
| Set bit `i` | `x \| (1 << i)` | i=0 → 1101 = 13 |
| Clear bit `i` | `x & ~(1 << i)` | i=2 → 1000 = 8 |
| Toggle bit `i` | `x ^ (1 << i)` | i=3 → 0100 = 4 |
| Remove lowest set bit | `x & (x - 1)` | 1000 = 8 |
| Isolate lowest set bit | `x & (-x)` | 0100 = 4 |
| Is power of two | `x > 0 && (x & (x - 1)) == 0` | 12 → false |
| Is odd | `x & 1` | 0 → even |
| Multiply / divide by 2ᵏ | `x << k`, `x >> k` | 12 >> 1 = 6 |
| All ones of length k | `(1 << k) - 1` | k=4 → 1111 |

### Why `x & (x - 1)` removes the lowest set bit

Subtracting 1 flips the lowest set bit to 0 and all the zeros below it to 1:

```
x     = 1011 0100
x - 1 = 1011 0011
x&x-1 = 1011 0000     ← lowest 1 gone, everything else untouched
```

## Operations & Complexity

| Operation | Time | Space | Notes |
|---|---|---|---|
| AND / OR / XOR / NOT / shift | O(1) | O(1) | Single CPU instruction |
| Count set bits (loop over 32) | O(32) | O(1) | Fixed width |
| Count set bits (Kernighan) | O(set bits) | O(1) | `x &= x - 1` until 0 |
| `__builtin_popcount(x)` | O(1) | O(1) | GCC/Clang builtin; `popcountll` for 64-bit |
| `__builtin_ctz(x)` / `clz` | O(1) | O(1) | Trailing / leading zeros (undefined for 0) |
| Enumerate all subsets of n items | O(2ⁿ · n) | O(1) | `for mask in 0..(1<<n)-1` |
| Enumerate submasks of a mask | O(2^popcount) | O(1) | `for (s = m; s; s = (s-1) & m)` |

## Patterns & Templates

### 1. XOR to cancel pairs

**When:** every element appears twice (or an even number of times) except one/two.

```cpp
int singleNumber(vector<int>& a) {
    int x = 0;
    for (int v : a) x ^= v;          // pairs cancel to 0
    return x;
}
```

**Example:** `[4,1,2,1,2]` → `4^1^2^1^2 = 4`.
Two unique numbers? XOR all → `a^b`; split by its lowest set bit into two groups.

### 2. Count bits / Brian Kernighan

**When:** Hamming weight, Hamming distance (`popcount(a ^ b)`), parity.

```cpp
int popcount(unsigned int x) {
    int c = 0;
    while (x) { x &= x - 1; c++; }   // drop one set bit per iteration
    return c;
}
```

**Example:** `11 = 1011` → 1011 → 1010 → 1000 → 0 → 3 iterations.

### 3. Bitmask subset enumeration

**When:** n ≤ ~20 and you must try every subset.

```cpp
void allSubsets(const vector<int>& a) {
    int n = a.size();
    for (int mask = 0; mask < (1 << n); mask++) {
        vector<int> subset;
        for (int i = 0; i < n; i++)
            if (mask & (1 << i)) subset.push_back(a[i]); // bit i on → include a[i]
        // process subset
    }
}
```

**Example:** `a = [x, y, z]`, `mask = 5 = 101` → `{x, z}`.

### 4. DP on bits

**When:** a value for `i` can be derived from `i` with a bit removed.

```cpp
vector<int> countBits(int n) {
    vector<int> dp(n + 1, 0);
    for (int i = 1; i <= n; i++) dp[i] = dp[i >> 1] + (i & 1); // drop last bit, add it back
    return dp;
}
```

**Example:** `n = 5` → `[0,1,1,2,1,2]`.

### 5. Bit-by-bit construction (per-bit counting)

**When:** "every element appears 3 times except one", "sum of XOR / AND over pairs".

```cpp
int singleNumberIII_thrice(vector<int>& a) {     // others appear 3 times
    int res = 0;
    for (int b = 0; b < 32; b++) {
        int cnt = 0;
        for (int v : a) cnt += (v >> b) & 1;
        if (cnt % 3) res |= (1u << b);           // leftover bit belongs to the unique number
    }
    return res;
}
```

**Example:** `[2,2,3,2]` → bit0 count 1 → set; bit1 count 4 → 4%3=1 → set → `3`.

## Common Pitfalls

- **Operator precedence:** `x & 1 == 0` parses as `x & (1 == 0)`. Always write `(x & 1) == 0`.
- **Shifting signed negatives:** `>>` on negative `int` is arithmetic (implementation-defined
  before C++20); use `unsigned` when treating bits as raw data.
- **Shifting by ≥ width** (`1 << 32` on `int`) is undefined behaviour. Use `1LL << k` for k ≥ 31.
- **`1 << 31`** overflows a signed `int`; use `1u << 31`.
- **`__builtin_ctz(0)` / `clz(0)`** are undefined — check for 0 first.
- **Power-of-two check without `x > 0`** — `0 & -1 == 0` wrongly passes, and `INT_MIN` too.
- **`-x` for `INT_MIN`** overflows; cast to `long long` or `unsigned` first.

## Problems in this Topic

- [01 – Single Number](./problems/01-single-number/) — XOR everything; pairs cancel.
- [02 – Number of 1 Bits](./problems/02-number-of-1-bits/) — Kernighan's `n &= n - 1`.
- [03 – Counting Bits](./problems/03-counting-bits/) — DP: `dp[i] = dp[i >> 1] + (i & 1)`.
- [04 – Power of Two](./problems/04-power-of-two/) — exactly one set bit: `n > 0 && !(n & (n - 1))`.

## Checklist

- [ ] I can convert between decimal and binary and explain two's complement.
- [ ] I can check, set, clear and toggle the i-th bit from memory.
- [ ] I can explain why `x & (x - 1)` drops the lowest set bit and `x & -x` isolates it.
- [ ] I can use XOR to find a unique element in O(1) space.
- [ ] I can count set bits three ways (loop, Kernighan, builtin).
- [ ] I can enumerate all subsets with a bitmask.
- [ ] I can avoid precedence, overflow and signed-shift bugs.
