---
title: Foundations – Practice Set
type: practice
---

## Easy

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Count Digits | Digit extraction | https://www.geeksforgeeks.org/problems/count-digits5716/1 | `n % 10` gives the last digit, `n / 10` drops it. |
| 2 | Palindrome Number | Digit extraction | https://leetcode.com/problems/palindrome-number/ | Reverse only half the number to avoid overflow. |
| 3 | Fizz Buzz | Loops / modulo | https://leetcode.com/problems/fizz-buzz/ | Check `% 15` first. |
| 4 | Fibonacci Number | Recursion → memo | https://leetcode.com/problems/fibonacci-number/ | Two variables are enough for O(1) space. |
| 5 | Armstrong Number | Digit extraction | https://www.geeksforgeeks.org/problems/armstrong-numbers2727/1 | Count digits first, then sum `d^k`. |
| 6 | Add Digits | Math | https://leetcode.com/problems/add-digits/ | Digital root: `1 + (n - 1) % 9`. |
| 7 | Power of Three | Loops / math | https://leetcode.com/problems/power-of-three/ | Keep dividing by 3 while divisible. |

## Medium

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Reverse Integer | Overflow-safe math | https://leetcode.com/problems/reverse-integer/ | Check `rev > INT_MAX / 10` before multiplying. |
| 2 | Count Primes | Sieve of Eratosthenes | https://leetcode.com/problems/count-primes/ | Start crossing out at `i*i`. |
| 3 | Pow(x, n) | Fast exponentiation | https://leetcode.com/problems/powx-n/ | `x^n = (x^(n/2))^2`; careful with `n = INT_MIN`. |
| 4 | All Divisors of a Number | √n enumeration | https://www.geeksforgeeks.org/problems/all-divisors-of-a-number/1 | Divisors come in pairs `(i, n/i)`. |
| 5 | Sqrt(x) | Binary search on answer | https://leetcode.com/problems/sqrtx/ | Use `long long` for `mid * mid`. |
| 6 | Kth Largest Element in an Array | STL priority_queue | https://leetcode.com/problems/kth-largest-element-in-an-array/ | Min-heap of size k. |

## Hard

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Count Primes in Range (Segmented Sieve) | Segmented sieve | https://www.geeksforgeeks.org/problems/count-primes-in-range1604/1 | Sieve primes up to √R, then mark [L, R]. |
| 2 | Super Pow | Modular exponentiation | https://leetcode.com/problems/super-pow/ | `a^[d1..dk] = (a^[d1..dk-1])^10 * a^dk`. |
| 3 | Basic Calculator | Stack + parsing | https://leetcode.com/problems/basic-calculator/ | Push current result & sign on `(`. |
| 4 | Number of Digit One | Digit math | https://leetcode.com/problems/number-of-digit-one/ | Count contribution of each digit position. |
| 5 | Sliding Window Median | multiset / two heaps | https://leetcode.com/problems/sliding-window-median/ | Practice `multiset` iterators. |

## Revision Plan

- **Day 1:** Re-read Big-O rules and the loop-analysis section. Solve Count Digits, Fibonacci, Reverse Integer without looking.
- **Day 3:** Without notes, write down the complexity of 10 loop snippets and 5 recurrences. Redo Check Prime and GCD.
- **Day 7:** Write from memory: fast I/O skeleton, min-heap declaration, `lower_bound` usage, custom comparator sort. Solve 2 Medium problems.
- **Day 21:** Timed session (45 min): one Medium + one Hard. State time/space aloud before coding.
