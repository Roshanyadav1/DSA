---
title: "Nth term of recursive sequence"
number: 117
slug: 117-nth-term-of-recursive-sequence
level: Basic
difficulty: Easy
patterns: [recursion, math]
link: https://www.geeksforgeeks.org/problems/recursive-sequence1611/1
---

## Problem

A sequence is built from groups of consecutive natural numbers: group 1 has one number, group 2
has the next two, group 3 the next three, and so on. Multiply the numbers inside each group, and
`F(n)` is the sum of the first `n` group products:

`F(n) = 1 + (2·3) + (4·5·6) + (7·8·9·10) + …` (n terms). Return `F(n) mod (10^9 + 7)`.

- **Input:** integer `n` (`1 ≤ n ≤ 100`).
- **Output:** `F(n) mod 1e9+7`.

## Example

```text
Input:  n = 5
Output: 365527
Explanation: 1 + 6 + 120 + 5040 + 360360 = 365527

Input:  n = 7
Output: 6997165   (raw sum 6006997207, taken mod 1e9+7)
```

## Approach

**Intuition:** each term only needs two pieces of state: *which group* we are on (`i`, its size)
and *which number the group starts at* (`start`). After group `i`, the next group starts at
`start + i`. That gives a natural recursion: `F(i, start) = product(start … start+i-1) + F(i+1, start+i)`,
stopping after group `n`.

1. `solve(i, start)`: if `i > n` return `0` (base case).
2. Multiply `start, start+1, …, start+i-1` (mod `M`) to get the group product.
3. Return `(product + solve(i + 1, start + i)) % M`.
4. Answer = `solve(1, 1)`.

## Dry Run

`n = 5`

| i (group size) | start | numbers | product | running sum |
|----------------|-------|---------|---------|-------------|
| 1 | 1 | 1 | 1 | 1 |
| 2 | 2 | 2,3 | 6 | 7 |
| 3 | 4 | 4,5,6 | 120 | 127 |
| 4 | 7 | 7..10 | 5040 | 5167 |
| 5 | 11 | 11..15 | 360360 | 365527 |

## Complexity

- **Time:** `O(n²)`, group `i` has `i` multiplications: `1 + 2 + … + n`.
- **Space:** `O(n)` recursion depth (`O(1)` iteratively).

## Edge Cases

- `n = 1` → `1`.
- Products overflow quickly: apply `% M` after **every** multiplication, using `long long`.
- Group start for group `i` is `i(i-1)/2 + 1`, handy for checking.

## Tips & Tricks

- Recognize it: when a sequence term depends on "where the previous term ended", carry that as a recursion parameter.
- Write the state explicitly (`i`, `start`) before coding; the recursion falls out of it.
- Common mistake: multiplying two values near `1e9+7` in `int`; always cast to `long long`.
- The same "pass the state forward" idea solves sums like `1 + (1+2) + (1+2+3) + …`.

## Interview Follow-ups

- Return the n-th group product alone, not the sum.
- General linear recurrence `F(n) = a·F(n-1) + b·F(n-2)` with memoization or matrix power.
- Make it iterative and `O(1)` extra space.
