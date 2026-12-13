---
title: Fibonacci Number (Recursion)
slug: fibonacci-recursion
difficulty: Easy
order: 4
patterns: [recursion, memoization, dynamic-programming]
companies: [Amazon, Adobe, Apple, Microsoft]
leetcode: https://leetcode.com/problems/fibonacci-number/
---

## Problem

The Fibonacci sequence is `F(0) = 0`, `F(1) = 1`, and `F(n) = F(n-1) + F(n-2)` for `n > 1`.
Given `n`, return `F(n)`. This problem is the classic playground for learning **how recursion
works and how to analyse it**.

## Examples

```text
Input:  n = 2
Output: 1
Explanation: F(2) = F(1) + F(0) = 1 + 0 = 1
```

```text
Input:  n = 4
Output: 3
Explanation: 0, 1, 1, 2, 3 -> F(4) = 3
```

```text
Input:  n = 10
Output: 55
```

## Constraints

- `0 ≤ n ≤ 30` on LeetCode (so even O(2ⁿ) passes there, but we'll do better). With `long long`
  the iterative version works up to `n = 92`.

## Intuition

The definition *is* a recursive function: a **base case** (`n ≤ 1`) and a **recursive case** that
calls itself on smaller inputs. Every recursion needs both — without a base case it never stops
(stack overflow).

But draw the recursion tree for `fib(5)`:

```
                         fib(5)
                /                    \
           fib(4)                    fib(3)
          /      \                  /      \
     fib(3)      fib(2)        fib(2)     fib(1)
     /    \      /    \        /    \
 fib(2) fib(1) fib(1) fib(0) fib(1) fib(0)
 /    \
fib(1) fib(0)
```

`fib(3)` is computed **twice**, `fib(2)` **three times**. The tree roughly doubles each level →
~2ⁿ calls. The fix: **remember** answers you already computed (memoisation) — the first step
towards dynamic programming.

## Approach 1: Brute Force

Plain recursion straight from the definition.

```cpp
int fib(int n) { return n <= 1 ? n : fib(n - 1) + fib(n - 2); }
```

- **Time:** O(2ⁿ) (more precisely O(φⁿ), φ ≈ 1.618) — the number of nodes in the tree.
- **Space:** O(n) — the deepest path is `fib(n) → fib(n-1) → … → fib(0)`.

## Approach 2: Optimal

**2a. Top-down memoisation** — same recursion plus a cache:

1. Create `memo` of size `n + 1` filled with -1.
2. In `fib(n)`: if `n ≤ 1` return `n`; if `memo[n] != -1` return it.
3. Otherwise compute `memo[n] = fib(n-1) + fib(n-2)` and return it.

Each `n` is computed once → **O(n) time, O(n) space**.

**2b. Bottom-up with two variables (best)**:

1. `prev2 = 0` (F(0)), `prev1 = 1` (F(1)).
2. For `i = 2..n`: `cur = prev1 + prev2; prev2 = prev1; prev1 = cur`.
3. Return `prev1` (or `n` if `n < 2`).

**O(n) time, O(1) space.** (There is also an O(log n) matrix-exponentiation method — a good
follow-up to mention.)

## Dry Run

Bottom-up for `n = 4`:

| i | prev2 (F(i-2)) | prev1 (F(i-1)) | cur = prev1 + prev2 | after update (prev2, prev1) |
|---|---|---|---|---|
| start | 0 | 1 | — | (0, 1) |
| 2 | 0 | 1 | 1 | (1, 1) |
| 3 | 1 | 1 | 2 | (1, 2) |
| 4 | 1 | 2 | 3 | (2, **3**) |

Answer: `prev1 = 3` ✓

Call order for naive `fib(4)` (to see the stack):

| Call stack (top on right) | Returns |
|---|---|
| fib(4) → fib(3) → fib(2) → fib(1) | 1 |
| fib(4) → fib(3) → fib(2) → fib(0) | 0 → fib(2) = 1 |
| fib(4) → fib(3) → fib(1) | 1 → fib(3) = 2 |
| fib(4) → fib(2) → fib(1), fib(0) | 1, 0 → fib(2) = 1 |
| fib(4) | 2 + 1 = **3** |

## Complexity

| Version | Time | Space |
|---|---|---|
| Naive recursion | O(2ⁿ) | O(n) stack |
| Memoised recursion | O(n) | O(n) memo + O(n) stack |
| Bottom-up, two variables | O(n) | O(1) |
| Matrix exponentiation | O(log n) | O(1) |

## Edge Cases

- `n = 0` → 0, `n = 1` → 1 (base cases must handle both).
- Overflow: `F(47)` exceeds `int`; `F(93)` exceeds `long long`. For huge `n` problems ask for
  the answer modulo 10⁹+7.

## Follow-ups & Interview Tips

- Use this problem to *explain* recursion: base case, recursive case, call stack, recursion tree.
- Interviewers often ask: "What is the time complexity of the naive version and why?" — draw the tree.
- Natural progression: recursion → memoisation (top-down DP) → tabulation (bottom-up DP) → space
  optimisation. The exact same steps solve **Climbing Stairs** and **House Robber**.

## Related Problems

- [Climbing Stairs](https://leetcode.com/problems/climbing-stairs/)
- [N-th Tribonacci Number](https://leetcode.com/problems/n-th-tribonacci-number/)
- [Min Cost Climbing Stairs](https://leetcode.com/problems/min-cost-climbing-stairs/)
- [Pow(x, n)](https://leetcode.com/problems/powx-n/)
