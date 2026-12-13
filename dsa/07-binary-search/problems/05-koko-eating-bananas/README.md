---
title: Koko Eating Bananas
slug: koko-eating-bananas
difficulty: Medium
order: 5
patterns: [binary-search, binary-search-on-answer]
companies: [Airbnb, Google, Amazon, Meta, Uber]
leetcode: https://leetcode.com/problems/koko-eating-bananas/
---

## Problem

There are `n` piles of bananas; pile `i` has `piles[i]` bananas. Koko picks an eating speed `k`
(bananas/hour). Each hour she chooses one pile and eats `k` bananas from it; if the pile has fewer
than `k`, she eats the whole pile and **doesn't** move to another pile that hour. The guards return
in `h` hours. Return the **minimum integer `k`** that lets her finish all piles within `h` hours.

## Examples

```text
Input:  piles = [3,6,7,11], h = 8
Output: 4
Explanation: at k=4 hours = 1+2+2+3 = 8 ≤ 8. At k=3 hours = 1+2+3+4 = 10 > 8.
```

```text
Input:  piles = [30,11,23,4,20], h = 5
Output: 30
Explanation: only 5 hours for 5 piles → each pile must take 1 hour → k = max pile = 30.
```

```text
Input:  piles = [30,11,23,4,20], h = 6
Output: 23
```

## Constraints

- `1 <= piles.length <= 10^4`
- `piles.length <= h <= 10^9`
- `1 <= piles[i] <= 10^9`

## Intuition

The question is "**minimum** `k` such that **it is possible** to finish in `h` hours". That wording
is the signature of **binary search on the answer**.

Hours needed at speed `k` is `Σ ceil(piles[i] / k)`, which **decreases** (never increases) as `k`
grows. So feasibility is monotonic:

```text
k:         1   2   3   4   5  ...  11
hours:    27  15  10   8   8  ...   4
≤ h (8)?   F   F   F   T   T  ...   T
                       ^ answer = first T
```

Search range: `k = 1` (slowest possible) to `k = max(piles)` (one hour per pile — always enough
since `h >= n`).

## Approach 1: Brute Force

Try `k = 1, 2, 3, …` and return the first `k` whose total hours ≤ `h`.

- Time: **O(max(piles) · n)** — up to 10⁹ · 10⁴, way too slow.
- Space: **O(1)**.

## Approach 2: Optimal

1. `lo = 1`, `hi = max(piles)`.
2. While `lo < hi`:
   1. `mid = lo + (hi − lo) / 2`.
   2. Compute `hours(mid) = Σ (p + mid − 1) / mid` (integer ceiling) using `long long`.
   3. If `hours(mid) <= h` → feasible, try slower: `hi = mid`.
   4. Else → too slow: `lo = mid + 1`.
3. Return `lo`.

## Dry Run

`piles = [3,6,7,11], h = 8`

| lo | hi | mid | hours = ⌈3/mid⌉+⌈6/mid⌉+⌈7/mid⌉+⌈11/mid⌉ | ≤ 8? | action |
|---|---|---|---|---|---|
| 1 | 11 | 6 | 1+1+2+2 = 6 | yes | hi = 6 |
| 1 | 6 | 3 | 1+2+3+4 = 10 | no | lo = 4 |
| 4 | 6 | 5 | 1+2+2+3 = 8 | yes | hi = 5 |
| 4 | 5 | 4 | 1+2+2+3 = 8 | yes | hi = 4 |
| 4 | 4 | – | – | stop | return **4** |

## Complexity

- **Time: O(n · log(max(piles)))** — ~30 iterations × n piles.
- **Space: O(1)**.

## Edge Cases

- `h == n` → answer is `max(piles)`.
- `h` huge → answer can be 1.
- Hours sum can exceed 32-bit (10⁴ piles × 10⁹ hours at k=1) → accumulate in `long long`.
- Ceiling division: `(p + k − 1) / k`, not `p / k`.

## Follow-ups & Interview Tips

- Name the pattern explicitly: "minimise k subject to a monotonic feasibility check."
- Justify the bounds — interviewers check you didn't pick `hi = sum(piles)` without reason (it also
  works, just more iterations).
- Same template: [Capacity To Ship Packages Within D Days](https://leetcode.com/problems/capacity-to-ship-packages-within-d-days/),
  [Minimum Number of Days to Make m Bouquets](https://leetcode.com/problems/minimum-number-of-days-to-make-m-bouquets/),
  [Split Array Largest Sum](https://leetcode.com/problems/split-array-largest-sum/).

## Related Problems

- [Capacity To Ship Packages Within D Days](https://leetcode.com/problems/capacity-to-ship-packages-within-d-days/)
- [Find the Smallest Divisor Given a Threshold](https://leetcode.com/problems/find-the-smallest-divisor-given-a-threshold/)
- [Split Array Largest Sum](https://leetcode.com/problems/split-array-largest-sum/)
- [Aggressive Cows (GFG)](https://www.geeksforgeeks.org/problems/aggressive-cows/1)
