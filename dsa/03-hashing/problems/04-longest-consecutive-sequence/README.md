---
title: Longest Consecutive Sequence
slug: longest-consecutive-sequence
difficulty: Medium
order: 4
patterns: [hashing, set]
companies: [Google, Amazon, Meta, Microsoft, Uber]
leetcode: https://leetcode.com/problems/longest-consecutive-sequence/
---

## Problem

Given an **unsorted** integer array `nums`, return the length of the longest run of consecutive
integers (`x, x+1, x+2, …`) whose values all appear in the array. The elements need not be adjacent
in the array. Your algorithm must run in **O(n)** time.

## Examples

```text
Input:  nums = [100, 4, 200, 1, 3, 2]
Output: 4
Explanation: 1, 2, 3, 4 are all present.
```

```text
Input:  nums = [0, 3, 7, 2, 5, 8, 4, 6, 0, 1]
Output: 9
Explanation: 0 through 8.
```

```text
Input:  nums = []
Output: 0
```

## Constraints

- `0 ≤ nums.length ≤ 10⁵`
- `-10⁹ ≤ nums[i] ≤ 10⁹`

## Intuition

Sorting would make runs adjacent, but that's O(n log n) and the problem demands O(n). With a hash
set we can ask "is `x + 1` present?" in O(1), so from any number we can walk its run.

The trap: walking from **every** number is O(n²) (`[1..n]` would walk n, n−1, n−2, …). Fix: only
start walking from a number that **begins** a run — one whose predecessor `x − 1` is **not** in the
set. Each number is then visited by at most one walk.

```
 set = {100, 4, 200, 1, 3, 2}

 number line:  1  2  3  4  .....  100  .....  200
               ^start (0 absent)  ^start      ^start
               walk 1→2→3→4 (len 4)  len 1     len 1
 4, 3, 2 are skipped as starts because 3, 2, 1 exist.
```

## Approach 1: Brute Force

Sort, then scan counting consecutive values (skip equal duplicates, reset on gaps). O(n log n)
time, O(1) extra — simple and often acceptable, but violates the O(n) requirement.

(True brute force — for each `x`, repeatedly linear-search for `x+1` — is O(n³).)

## Approach 2: Optimal

1. Insert all numbers into `unordered_set<int> st` (removes duplicates too).
2. `best = 0`.
3. For each `x` in `st`:
   1. If `x − 1` is in `st` → skip (not a run start).
   2. Else `len = 1`; while `x + len` in `st` → `len++`.
   3. `best = max(best, len)`.
4. Return `best`.

## Dry Run

`nums = [100, 4, 200, 1, 3, 2]` (iteration order of a hash set is arbitrary; shown in input order)

| x | x−1 in set? | start? | walk | len | best |
|---|---|---|---|---|---|
| 100 | 99 no | yes | 101 absent | 1 | 1 |
| 4 | 3 yes | no | — | — | 1 |
| 200 | 199 no | yes | 201 absent | 1 | 1 |
| 1 | 0 no | yes | 2 ✓, 3 ✓, 4 ✓, 5 ✗ | 4 | **4** |
| 3 | 2 yes | no | — | — | 4 |
| 2 | 1 yes | no | — | — | 4 |

## Complexity

- **Time:** O(n) average — building the set is O(n); each element is checked as a start once and
  visited by at most one inner walk, so total inner steps ≤ n.
- **Space:** O(n) for the set.

## Edge Cases

- Empty array → 0.
- Duplicates (`[1, 2, 2, 3]`) → the set dedupes; answer 3.
- Negative numbers and runs crossing zero (`[-1, 0, 1]`) → 3.
- `x + len` near `INT_MAX` could overflow — use `long long` for the probe if values reach the limit.

## Follow-ups & Interview Tips

- Explicitly argue the **amortised O(n)**: "the inner while only runs from run starts, so across the
  whole loop it touches each number once." Interviewers specifically probe this.
- Iterate over the **set**, not the array, to avoid repeating work for duplicates.
- Alternative: **Union-Find** joining `x` with `x+1` — also near O(n), more code.
- If the interviewer allows O(n log n), the sort solution uses O(1) extra space.

## Related Problems

- [Binary Tree Longest Consecutive Sequence](https://leetcode.com/problems/binary-tree-longest-consecutive-sequence/)
- [Longest Consecutive Subsequence (GFG)](https://www.geeksforgeeks.org/problems/longest-consecutive-subsequence2449/1)
- [Contains Duplicate](../02-contains-duplicate/)
- [Missing Ranges](https://leetcode.com/problems/missing-ranges/)
