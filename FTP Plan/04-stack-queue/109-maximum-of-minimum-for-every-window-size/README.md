---
title: "Maximum of minimum for every window size"
number: 109
slug: 109-maximum-of-minimum-for-every-window-size
level: Advanced
difficulty: Hard
patterns: [monotonic-stack, array]
link: https://www.geeksforgeeks.org/problems/maximum-of-minimum-for-every-window-size3453/1
---

## Problem

Given an array `a` of size `n`, for every window size `k = 1..n` take the **minimum** of each
window of size `k`, and report the **maximum** among those minimums. Return `n` answers.

## Example

```text
Input:  [10, 20, 30, 50, 10, 70, 30]
Output: [70, 30, 20, 10, 10, 10, 10]
k=1: max element = 70
k=2: windows' mins = 10,20,30,10,10,30 → 30
k=3: mins = 10,20,10,10,10 → 20
```

## Approach

Flip the question around. Instead of asking for each window which element is its minimum, ask for
each element **how large a window it can be the minimum of**. That window stretches from the
previous smaller element to the next smaller element, so `len[i] = R[i] - L[i] - 1` (the same
boundaries as #101). Then `a[i]` is a candidate answer for size `len[i]`, so `ans[len] = max(ans[len], a[i])`.

Some sizes get no candidate. If `a[i]` is the minimum of a window of size `len`, then for any
smaller size, some window inside it has a minimum `>= a[i]`. So `ans[k] >= ans[k+1]`, and we fill
from right to left with `ans[k] = max(ans[k], ans[k+1])`.

Brute force: for each k, take the min of every window. That is O(n³), or O(n²) with a sliding minimum.

1. `L[i]` = index of the previous strictly smaller element (-1 if none), using a monotonic stack.
2. `R[i]` = index of the next strictly smaller element (n if none), using a monotonic stack.
3. `ans[R[i] - L[i] - 1] = max(…, a[i])`.
4. For `k = n-1` down to 1: `ans[k] = max(ans[k], ans[k+1])`.

## Dry Run

| i | a[i] | L | R | len | ans[len] after |
|---|---|---|---|---|---|
| 0 | 10 | -1 | 7 | 7 | ans[7] = 10 |
| 1 | 20 | 0 | 4 | 3 | ans[3] = 20 |
| 2 | 30 | 1 | 4 | 2 | ans[2] = 30 |
| 3 | 50 | 2 | 4 | 1 | ans[1] = 50 |
| 4 | 10 | -1 | 7 | 7 | ans[7] = 10 |
| 5 | 70 | 4 | 6 | 1 | ans[1] = 70 |
| 6 | 30 | 4 | 7 | 2 | ans[2] = 30 |

Fill right to left: ans[6..4] = 10, ans[3] = 20, ans[2] = 30, ans[1] = 70, which gives `[70,30,20,10,10,10,10]`.

## Complexity

- **Time:** O(n). Two monotonic-stack passes and one fill pass.
- **Space:** O(n) for L, R, ans and the stack.

## Edge Cases

- All equal elements → every answer equals that value.
- Sorted increasing `[1,2,3]` → `[3,2,1]`.
- `n = 1` → `[a[0]]`.
- Unfilled sizes are covered by the right-to-left max pass (initialize with `INT_MIN`).

## Tips & Tricks

- "For every element, the widest range where it is the min/max" means previous and next smaller boundaries via monotonic stacks.
- Reuse the #101 machinery: the same `L`/`R`, but a different aggregate.
- The fill step `ans[k] = max(ans[k], ans[k+1])` is the non-obvious part, so be ready to justify it.
- Strict vs non-strict comparisons do not change the result here, but be consistent.

## Interview Follow-ups

- Sum of subarray minimums (LeetCode 907), which counts contributions with the same `L`/`R`.
- Answer for a single given k: the sliding window minimum deque (#102 flipped).
- Minimum of maximums for every window size (symmetric).
- Largest rectangle in histogram (#101), which is the same pattern with area as the score.
