---
title: "Aggressive cows (binary search on answer)"
number: 138
slug: 138-aggressive-cows
level: Core
difficulty: Medium
patterns: [binary-search-on-answer, greedy]
link: https://www.geeksforgeeks.org/problems/aggressive-cows/1
---

## Problem

You have `n` stalls at positions `stalls[i]` on a line and `k` cows. Place the cows in stalls
(at most one per stall) so that the **minimum distance between any two cows is as large as
possible**. Return that largest minimum distance.

- Input: `vector<int> stalls` (unsorted, distinct), `int k` (2 ≤ k ≤ n)
- Output: the maximum possible minimum gap

## Example

```text
Input:  stalls = [1,2,8,4,9], k = 3
Output: 3        (cows at 1, 4, 8 -> gaps 3 and 4)

Input:  stalls = [10,1,2,7,5], k = 3
Output: 4        (cows at 1, 5, 10)
```

## Approach

Flip the question: *can we place k cows with every gap ≥ d?* That check is easy and greedy:
put the first cow in the first stall, then put each next cow in the first stall at least `d`
past the previous cow. If this works for `d`, it also works for every smaller `d`. The answer
is monotonic, so binary search for the **largest feasible d**.
Brute force: try every d from 1 to `max - min`, each with an O(n) check, giving O(n · range).

1. Sort `stalls`.
2. Search `d` in `[1, stalls[n-1] - stalls[0]]`.
3. `canPlace(d)`: `count = 1, last = stalls[0]`; for each stall, if `stall - last >= d` then `count++` and `last = stall`. Return `count >= k`.
4. If feasible, record `ans = mid` and try larger (`lo = mid + 1`), else `hi = mid - 1`.

## Dry Run

Sorted `stalls = [1,2,4,8,9]`, `k = 3`

| lo | hi | mid (d) | greedy placement | cows | feasible? | action |
|----|----|---------|------------------|------|-----------|--------|
| 1 | 8 | 4 | 1, 8 | 2 | no | hi = 3 |
| 1 | 3 | 2 | 1, 4, 8 | 3 | yes | ans = 2, lo = 3 |
| 3 | 3 | 3 | 1, 4, 8 | 3 | yes | ans = 3, lo = 4 (stop) |

Answer: **3**.

## Complexity

- **Time:** O(n log n + n log R), where R = max − min. Sorting, plus an O(n) check per binary-search step.
- **Space:** O(1) extra (ignoring the sort).

## Edge Cases

- `k == 2`: the answer is `max - min` (cows at both ends).
- `k == n`: the answer is the smallest adjacent gap.
- Unsorted input: you **must** sort first, or the greedy check is wrong.
- Large coordinates (up to 10⁹): differences fit in `int`, but be careful with `lo + hi`.

## Tips & Tricks

- Keywords: "maximize the minimum" or "minimize the maximum" means **binary search on the answer**.
- Recipe: (1) define the answer range, (2) write a greedy `feasible(x)`, (3) confirm monotonicity, (4) binary search.
- Greedy placement is optimal because putting a cow as early as possible never hurts later placements.
- Mistake: binary searching over indices instead of distances.

## Interview Follow-ups

- Magnetic Force Between Two Balls (LeetCode 1552), the same problem.
- Also return the actual stall positions used.
- Place k gas stations to minimize the maximum distance (LeetCode 774, binary search on doubles).
- Points in 2D: maximize the minimum Manhattan distance (much harder).
