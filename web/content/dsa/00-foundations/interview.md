---
title: Foundations – Interview Questions
type: interview
---

## Conceptual Questions

### Q1. What does Big-O notation actually measure?

It describes how the number of basic operations (or memory) **grows** as the input size `n`
grows, ignoring constants and lower-order terms. It is about scalability, not wall-clock time:
an O(n) algorithm with a huge constant can be slower than O(n²) for tiny `n`, but it will always
win once `n` is large enough.

### Q2. What is the difference between O, Ω and Θ?

`O` is an upper bound, `Ω` a lower bound, `Θ` a tight bound (both). Example: linear search is
`O(n)` worst case and `Ω(1)` best case (target at index 0). Merge sort is `Θ(n log n)` in every case.

### Q3. What is the time complexity of this loop: `for (i = 1; i < n; i *= 2)`?

O(log n). `i` takes values 1, 2, 4, …, 2ᵏ and stops when 2ᵏ ≥ n, i.e. after `k = log2 n` steps.

### Q4. A `for` loop contains a `while` loop. Is it always O(n²)?

No. If the inner loop's pointer never resets (it only moves forward across the whole run, as in
sliding window or monotonic stack), its *total* work over all outer iterations is O(n). This is
**amortised analysis**; the overall complexity is O(n).

### Q5. What is amortised O(1) for `vector::push_back`?

When the vector is full it allocates ~2× capacity and copies everything (O(n)). But that happens
after 1, 2, 4, 8, … pushes, so total copy work for `n` pushes is `1 + 2 + 4 + … + n < 2n`.
Spread over `n` operations → O(1) each on average.

### Q6. How do you find the complexity of a recursive function?

Write the recurrence, then draw the recursion tree: total work = sum of work at every node.
Naive Fibonacci `T(n) = T(n-1) + T(n-2) + O(1)` has ~2ⁿ nodes → O(2ⁿ). Merge sort
`T(n) = 2T(n/2) + O(n)` has log n levels each doing O(n) → O(n log n). Space = max depth.

### Q7. `map` vs `unordered_map` — when do you pick which?

| | `map` | `unordered_map` |
|---|---|---|
| Structure | red-black tree | hash table |
| Ops | O(log n) guaranteed | O(1) average, O(n) worst |
| Order | keys sorted | no order |
| Extras | `lower_bound`, floor/ceil | — |

Use `unordered_map` for plain lookups/counting; `map` when you need ordering or range queries,
or when worst-case guarantees matter (anti-hash tests).

### Q8. How do you make a min-heap in C++?

`priority_queue<int, vector<int>, greater<int>> pq;`. The default `priority_queue<int>` is a
max-heap. For pairs/custom objects, pass a comparator; remember the comparator is "reversed":
returning `a > b` yields a min-heap.

### Q9. Why do we write `ios::sync_with_stdio(false); cin.tie(nullptr);`?

By default C++ streams are synchronised with C `stdio` and `cin` flushes `cout` before every
read. Turning both off makes I/O several times faster. After this, don't mix `printf` and `cout`.
Also prefer `'\n'` over `endl`, which forces a flush.

### Q10. What is the space complexity of a recursive DFS on a skewed tree of n nodes?

O(n), because the call stack holds one frame per level and a skewed tree has `n` levels. On a
balanced tree it would be O(log n).

### Q11. How do you avoid integer overflow?

Use `long long` (up to ~9.2·10¹⁸) whenever products or sums may exceed ~2·10⁹; cast before
multiplying (`1LL * a * b`); compute midpoints as `lo + (hi - lo) / 2`; for reversal-type problems
check `x > INT_MAX / 10` *before* `x * 10`.

### Q12. Given n ≤ 10⁵, which complexities are acceptable?

~10⁸ operations per second → O(n log n) ≈ 1.7·10⁶ and O(n) are fine; O(n²) = 10¹⁰ is too slow.
Use constraints to reverse-engineer the intended algorithm.

## Coding Questions Asked Frequently

| Problem | Companies | Key idea |
|---|---|---|
| Reverse Integer | Amazon, Bloomberg, Apple | Pop/push digits, pre-check overflow |
| Palindrome Number | Amazon, Microsoft | Reverse half the digits |
| Count Primes | Amazon, Microsoft, Google | Sieve of Eratosthenes, start at i² |
| Pow(x, n) | Meta, Amazon, LinkedIn | Binary exponentiation O(log n) |
| Fibonacci Number | Amazon, Adobe | Recursion → memo → two variables |
| GCD / LCM of two numbers | TCS, Infosys, Adobe | Euclid; `lcm = a / gcd * b` |
| Sqrt(x) | Amazon, Microsoft, Bloomberg | Binary search on answer, `long long` |

## How to Talk Through It

- **Always state complexity unprompted** — "This is O(n) time and O(1) extra space because…".
  Say *why*: "each element is pushed and popped at most once".
- **Read constraints aloud** and map them to a target complexity ("n is 10⁵ so I'm aiming for
  O(n log n) or better").
- **Name the STL container and its cost** as you choose it: "I'll use an `unordered_map` for O(1)
  average lookups; ordering isn't needed."
- **Mention overflow and edge cases** (n = 0, negatives, INT_MIN) before the interviewer does.
- **Start brute force, then optimise**: give the naive complexity, identify the bottleneck,
  and explain which idea removes it.
- For recursion, **mention stack space** and when it could overflow (depth ~10⁵+).
