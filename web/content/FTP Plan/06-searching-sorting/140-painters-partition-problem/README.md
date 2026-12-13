---
title: "Painter’s partition problem"
number: 140
slug: 140-painters-partition-problem
level: Core
difficulty: Hard
patterns: [binary-search-on-answer, greedy]
link: https://www.geeksforgeeks.org/problems/the-painters-partition-problem1535/1
---

## Problem

There are `n` boards with lengths `boards[i]` and `k` painters. Each painter takes 1 unit of time
per unit of length and may only paint a **contiguous** run of boards. All painters work at the
same time. Return the **minimum time** needed to paint all boards, which is the minimum possible
value of the largest workload.

- Input: `vector<int> boards`, `int k`
- Output: minimum total time (the largest sum among the k contiguous groups)

## Example

```text
Input:  boards = [5,10,30,20,15], k = 3
Output: 35       ([5,10] | [30] | [20,15] -> max(15, 30, 35))

Input:  boards = [10,20,30,40], k = 2
Output: 60       ([10,20,30] | [40])
```

## Approach

Because painters work in parallel, the finishing time is the **largest** workload. Guess a time
limit `T` and greedily give each painter boards until the next one would push them over `T`.
If that uses ≤ k painters, `T` is achievable, and so is every larger `T`. Binary search for the
smallest achievable `T`. This is Book Allocation (#139) with different wording. Unlike books,
a painter is allowed to paint nothing, so `k > n` is fine.
Brute force: DP over (board, painters), O(k · n²).

1. `lo = max(boards)`, `hi = sum(boards)`.
2. `paintersNeeded(T)`: running sum; start a new painter when `sum + board > T`.
3. If `paintersNeeded(mid) <= k`: `ans = mid`, `hi = mid - 1`; else `lo = mid + 1`.

## Dry Run

`boards = [5,10,30,20,15]`, `k = 3`, lo = 30, hi = 80

| lo | hi | mid (T) | groups | painters | action |
|----|----|---------|--------|----------|--------|
| 30 | 80 | 55 | [45] [35] | 2 | ans = 55, hi = 54 |
| 30 | 54 | 42 | [15] [30] [35] | 3 | ans = 42, hi = 41 |
| 30 | 41 | 35 | [15] [30] [35] | 3 | ans = 35, hi = 34 |
| 30 | 34 | 32 | [15] [30] [20] [15] | 4 | lo = 33 |
| 33 | 34 | 33, then 34 | 4 groups each | 4 | lo = 35 (stop) |

Answer: **35**.

## Complexity

- **Time:** O(n log(sum)).
- **Space:** O(1).

## Edge Cases

- `k >= n`: the answer is `max(boards)` (one board per painter, extra painters stay idle).
- `k == 1`: the answer is `sum(boards)`.
- A single board.
- Huge lengths or a time multiplier (the GFG variant multiplies by `time`): use `long long`.

## Tips & Tricks

- Recognize it: "k workers, contiguous segments, minimize the finishing time".
- It is the same code as Book Allocation and Split Array Largest Sum (LeetCode 410). Only the story changes.
- `lo = max(boards)` handles the "one board is too long" case automatically.
- Mistake: averaging (`sum / k`). Boards cannot be split, so greedy plus binary search is needed.

## Interview Follow-ups

- Each painter has a different speed (feasibility check becomes harder).
- Boards need not be contiguous (NP-hard; use heuristics or DP over subsets for small n).
- Return the partition itself, not only the time.
- Capacity to Ship Packages Within D Days (LeetCode 1011).
