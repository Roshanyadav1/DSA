---
title: "Find majority element (n/2 times)"
number: 13
slug: 013-find-majority-element
level: Intermediate
visualizer: moore-voting
difficulty: Easy
patterns: [boyer-moore-voting, counting]
link: https://leetcode.com/problems/majority-element/
---

## Problem

Given an array `nums` of size `n`, return the **majority element**, the value that appears
**more than `n/2` times**. The classic version guarantees that one exists. If it is not guaranteed,
return `-1` when there is none.

- Input: `nums`
- Output: the majority value (or `-1`)

## Example

```text
Input:  nums = [2, 2, 1, 1, 1, 2, 2]
Output: 2          (2 appears 4 times, and 4 > 7/2)

Input:  nums = [1, 2, 3]
Output: -1         (no element appears more than once)
```

## Approach

Brute force: count every element with a nested loop, O(n²). With a hash map: O(n) time and O(n) space.
Sorting and taking `nums[n/2]` costs O(n log n).

Intuition (**Boyer–Moore voting**): pair each majority vote with a different vote and cancel both.
The majority has more than half of all votes, so it cannot be fully cancelled, and it is the one
left standing at the end.

1. `candidate = none`, `count = 0`.
2. For each `x`:
   - if `count == 0`, set `candidate = x`;
   - if `x == candidate`, do `count++`, otherwise `count--`.
3. If a majority is not guaranteed, do a second pass and count `candidate`. Return it only if its count is `> n/2`.

## Dry Run

`nums = [2, 2, 1, 1, 1, 2, 2]`

| i | x | count before | action | candidate | count after |
|---|---|---|---|---|---|
| 0 | 2 | 0 | pick 2 | 2 | 1 |
| 1 | 2 | 1 | match | 2 | 2 |
| 2 | 1 | 2 | cancel | 2 | 1 |
| 3 | 1 | 1 | cancel | 2 | 0 |
| 4 | 1 | 0 | pick 1 | 1 | 1 |
| 5 | 2 | 1 | cancel | 1 | 0 |
| 6 | 2 | 0 | pick 2 | **2** | 1 |

Verify: 2 appears 4 times, and `4 > 3`, so the answer is **2**.

## Complexity

- Time: **O(n)**, one voting pass plus one verification pass.
- Space: **O(1)**, only `candidate` and `count`.

## Edge Cases

- Single element: it is the majority.
- No majority (when not guaranteed): verification returns `-1`.
- Exactly `n/2` occurrences is **not** a majority (it must be strictly more).
- Negative values work the same way.

## Tips & Tricks

- Signal: "appears more than n/2 times" plus "O(1) space" means Moore's voting.
- Memory hook: "a fight where every pair of different soldiers kills each other; the biggest army survives."
- The candidate is only *possibly* the majority. Always verify unless a majority is guaranteed.
- Common mistake: resetting `candidate` when `count` hits 0 instead of on the *next* element. Pick the candidate when `count == 0` **before** comparing.

## Interview Follow-ups

- Majority Element II: all elements appearing `> n/3` times (keep 2 candidates).
- Generalisation: `> n/k` times using `k-1` candidates.
- Majority in a stream or in a sliding range (segment tree of candidates).
- Check if a given target is the majority in a sorted array (binary search for its first occurrence).
