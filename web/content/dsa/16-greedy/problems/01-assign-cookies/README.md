---
title: Assign Cookies
slug: assign-cookies
difficulty: Easy
order: 1
patterns: [greedy, sorting, two-pointers]
companies: [Amazon, Adobe, Google]
leetcode: https://leetcode.com/problems/assign-cookies/
---

## Problem

Each child `i` has a **greed factor** `g[i]` — the minimum cookie size that makes them happy.
Each cookie `j` has size `s[j]`. A child gets **at most one** cookie and a cookie goes to at most
one child. Child `i` is content if they get a cookie with `s[j] >= g[i]`. Maximise the number of
content children.

## Examples

```text
Input:  g = [1, 2, 3], s = [1, 1]
Output: 1
Explanation: Both cookies have size 1; only the child with greed 1 can be satisfied.
```

```text
Input:  g = [1, 2], s = [1, 2, 3]
Output: 2
Explanation: Cookie 1 → child 1, cookie 2 → child 2 (cookie 3 is spare).
```

```text
Input:  g = [10, 9, 8, 7], s = [5, 6, 7, 8]
Output: 2
Explanation: Sorted: g = [7,8,9,10], s = [5,6,7,8] → 7→7, 8→8.
```

## Constraints

- `1 <= g.length <= 3 * 10^4`
- `0 <= s.length <= 3 * 10^4`
- `1 <= g[i], s[j] <= 2^31 - 1`

## Intuition

Matching "needs" with "resources" where bigger resources satisfy more needs → **sort both and
match small to small**.

Why? The least greedy child is the easiest to satisfy. Give them the **smallest cookie that
works** — using a bigger cookie would waste capacity that a greedier child might need.

Exchange argument: suppose an optimal assignment gives the least-greedy child `c` a cookie `B`,
while the smallest sufficient cookie `A` (≤ B) goes to someone else or nobody. Swap `A` and `B`:
`c` is still happy with `A`, and whoever had `A` is happy with the bigger `B`. Count unchanged →
greedy is optimal.

## Approach 1: Brute Force

For each child (in any order), scan all unused cookies and pick the **smallest** one that
satisfies them (or try every matching — exponential).

- Scan version: `O(n · m)` time, `O(m)` space for "used" flags.
- Correct only if children are processed from least to most greedy; still slow for 3·10^4².

## Approach 2: Optimal

1. Sort `g` ascending and `s` ascending.
2. Pointers `i = 0` (child), `j = 0` (cookie).
3. While both in range:
   - If `s[j] >= g[i]` → child `i` is content: `i++`.
   - Either way the cookie `j` is now used or too small for anyone remaining: `j++`.
4. Return `i` (number of content children).

## Dry Run

Example 3: after sorting `g = [7, 8, 9, 10]`, `s = [5, 6, 7, 8]`.

| step | i | g[i] | j | s[j] | s[j] >= g[i]? | action | content |
|---|---|---|---|---|---|---|---|
| 1 | 0 | 7 | 0 | 5 | no | discard cookie | 0 |
| 2 | 0 | 7 | 1 | 6 | no | discard cookie | 0 |
| 3 | 0 | 7 | 2 | 7 | yes | child 0 fed | 1 |
| 4 | 1 | 8 | 3 | 8 | yes | child 1 fed | 2 |
| end | 2 | – | 4 | – | – | cookies exhausted | **2** |

Example 1: `g = [1, 2, 3]`, `s = [1, 1]` → (i0,j0) 1≥1 feed → (i1,j1) 1≥2? no → j=2 stop → **1**.

## Complexity

- **Time:** `O(n log n + m log m)` for sorting; the two-pointer scan is `O(n + m)`.
- **Space:** `O(1)` extra (in-place sort; `std::sort` uses `O(log n)` stack).

## Edge Cases

- No cookies (`s` empty) → 0.
- All cookies too small → 0.
- More cookies than children → answer ≤ number of children; loop stops when `i` reaches end.
- Huge values up to `2^31 - 1` → comparisons only, no overflow risk.

## Follow-ups & Interview Tips

- **Alternative greedy:** iterate from the largest cookie and greediest child — also correct.
- **What if each child can take multiple cookies summing ≥ greed?** Then it's a bin-packing-like
  problem — NP-hard in general; greedy no longer optimal.
- **Boats to Save People** and **Two City Scheduling** use the same "sort + pair" idea.
- In the interview, explicitly say why we use the **smallest sufficient** cookie (don't waste).

## Related Problems

- [Boats to Save People](https://leetcode.com/problems/boats-to-save-people/)
- [Maximum Matching of Players With Trainers](https://leetcode.com/problems/maximum-matching-of-players-with-trainers/)
- [Two City Scheduling](https://leetcode.com/problems/two-city-scheduling/)
- [Lemonade Change](https://leetcode.com/problems/lemonade-change/)
