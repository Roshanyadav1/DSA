---
title: "Longest consecutive subsequence"
number: 27
slug: 027-longest-consecutive-subsequence
level: Advanced
related: dsa/03-hashing/problems/04-longest-consecutive-sequence
difficulty: Medium
patterns: [hashing, set]
link: https://leetcode.com/problems/longest-consecutive-sequence/
---

> 📖 Full deep-dive with more approaches: [Longest Consecutive Sequence](../../../dsa/03-hashing/problems/04-longest-consecutive-sequence/)

## Problem

Given an unsorted integer array `nums`, return the length of the longest set of values that form
consecutive integers `x, x+1, …, x+L−1`. The values need not be adjacent in the array. Target O(n).

## Example

```text
Input:  nums = [100, 4, 200, 1, 3, 2]
Output: 4          (1, 2, 3, 4)

Input:  nums = [0, 3, 7, 2, 5, 8, 4, 6, 0, 1]
Output: 9          (0 .. 8)
```

## Approach

**Intuition.** Put everything in a hash set for O(1) "is `x+1` present?" checks. Only start
counting from a **run start**, a value whose `x − 1` is absent. Then each number is walked over by
at most one run, so the total work is linear.

Brute force: sort and scan for runs, O(n log n).

1. Insert all values into `unordered_set st`.
2. For each `x` in `st` with `x − 1` not in `st`: walk `x+1, x+2, …` while present, count `len`.
3. Track `best = max(best, len)`.

## Dry Run

`nums = [100, 4, 200, 1, 3, 2]`

| x | x−1 present? | walk | len | best |
|---|--------------|------|-----|------|
| 100 | no | 101 absent | 1 | 1 |
| 4 | yes | skip | - | 1 |
| 200 | no | 201 absent | 1 | 1 |
| 1 | no | 2, 3, 4, then 5 absent | 4 | 4 |
| 3, 2 | yes | skip | - | 4 |

## Complexity

- **Time:** O(n) average. Each value is a start check once and part of at most one walk.
- **Space:** O(n) for the hash set.

## Edge Cases

- Empty array → 0.
- Duplicates `[1, 2, 2, 3]` → 3 (the set dedupes).
- Negatives and runs crossing zero `[-1, 0, 1]` → 3.
- Values near `INT_MAX`/`INT_MIN`: guard `x + 1` and `x − 1` against overflow.

## Tips & Tricks

- Recognize it: "longest run of consecutive values, any order, O(n)" → hash set + run starts.
- Remember the one line that makes it O(n): `if (st.count(x - 1)) continue;`.
- Iterate over the **set**, not the array, so duplicates don't repeat work.
- Common mistake: walking from every element, which degrades to O(n²).

## Interview Follow-ups

- Return the sequence itself, not just its length.
- Solve with Union-Find (union `x` with `x + 1`).
- Longest consecutive path in a binary tree.
