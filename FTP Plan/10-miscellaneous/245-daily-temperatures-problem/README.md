---
title: "Daily Temperatures Problem"
number: 245
slug: 245-daily-temperatures-problem
level: System Design & DSU
related: dsa/10-stack-queue/problems/05-daily-temperatures
difficulty: Medium
patterns: [monotonic-stack, array]
link: https://leetcode.com/problems/daily-temperatures/
---

> 📖 Full deep-dive with more approaches: [Daily Temperatures](../../../dsa/10-stack-queue/problems/05-daily-temperatures/)

## Problem

Given `temperatures[i]` for each day `i`, return `answer[i]` = the number of days you must wait after day `i` for a **strictly warmer** temperature, or `0` if no warmer day comes.

## Example

```text
Input:  temperatures = [73,74,75,71,69,72,76,73]
Output:               [ 1, 1, 4, 2, 1, 1, 0, 0]
```

```text
Input:  temperatures = [30,40,50,60]
Output:               [ 1, 1, 1, 0]
```

## Approach

**Intuition:** This is "next greater element", returned as a distance. Keep a stack of **indices of days still waiting** for a warmer day. Their temperatures are **decreasing** from bottom to top, because a warmer day would already have resolved the colder ones below it. When today is warmer than the top, today is the answer for that day: pop it and record `i − idx`. Keep popping while today is warmer, then push today.

Brute force: for each day, scan forward until a warmer day appears. That is O(n²).

1. `ans` = all zeros, with an empty stack of indices.
2. For `i = 0..n-1`: while the stack is non-empty and `t[i] > t[stack.top()]`, pop `j` and set `ans[j] = i − j`.
3. Push `i`.
4. Indices left on the stack never found a warmer day, so they keep `0`.

## Dry Run

`t = [73,74,75,71,69,72,76,73]` (the stack shows indices, with temps in parentheses)

| i | t[i] | pops (ans set) | stack after |
|---|------|----------------|-------------|
| 0 | 73 | – | 0(73) |
| 1 | 74 | 0 → ans[0]=1 | 1(74) |
| 2 | 75 | 1 → ans[1]=1 | 2(75) |
| 3 | 71 | – | 2, 3(71) |
| 4 | 69 | – | 2, 3, 4(69) |
| 5 | 72 | 4 → 1, 3 → 2 | 2, 5(72) |
| 6 | 76 | 5 → 1, 2 → 4 | 6(76) |
| 7 | 73 | – | 6, 7 |

## Complexity

- **Time:** O(n), because each index is pushed once and popped at most once.
- **Space:** O(n) for the stack in the worst case (strictly decreasing temperatures).

## Edge Cases

- Strictly decreasing input: nothing is ever popped, so all answers are `0`.
- Equal temperatures do **not** count as warmer. Use `>`, not `>=`.
- A single day gives `[0]`.
- The last day is always `0`.

## Tips & Tricks

- "Next greater/smaller element" or "how many days until" signals a **monotonic stack** of indices.
- Store **indices**, not values. You need them for the distance, and you can always look up the value.
- The stack is decreasing for "next greater" and increasing for "next smaller".
- Alternative O(1)-extra-space trick: go right to left and jump using `ans[j]` to skip days.
- Common mistake: using `>=` in the pop condition, which treats equal temperatures as warmer.

## Interview Follow-ups

- Next Greater Element II on a circular array (iterate `2n` and use `i % n`).
- Stock Span (LeetCode 901): the previous greater element, online.
- Largest Rectangle in Histogram: the previous and next smaller elements.
- Return the warmer day's temperature instead of the distance.
