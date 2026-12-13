---
title: "Josephus Problem"
number: 237
slug: 237-josephus-problem
level: Greedy & Scheduling
difficulty: Medium
patterns: [recursion, math, simulation]
link: https://leetcode.com/problems/find-the-winner-of-the-circular-game/
---

## Problem

`n` people stand in a circle, numbered `1..n`. Starting from person 1, count `k` people clockwise (including the one you start on). The `k`-th person is eliminated, and counting restarts from the next person. Repeat until one person remains. Return the **survivor's number**.

## Example

```text
Input:  n = 5, k = 2
Output: 3
Explanation: eliminated in order 2, 4, 1, 5 → survivor 3
```

```text
Input:  n = 6, k = 5
Output: 1
```

## Approach

**Intuition:** After the first elimination, we face the **same problem with n − 1 people**, just relabelled: the person right after the eliminated one becomes the new "position 0". If `J(n−1)` is the survivor's 0-indexed position in the smaller circle, shifting back by `k` gives its position in the original circle:

`J(1) = 0`, `J(n) = (J(n−1) + k) mod n`.

Brute force: simulate with a list or queue, removing every k-th person. That is O(n·k) with a queue, or O(n²) with vector erase.

1. `res = 0` (the survivor's index when only 1 person is left).
2. For `m = 2..n`: `res = (res + k) % m`.
3. Return `res + 1` (convert to 1-indexed).

## Dry Run

`n = 5, k = 2`

| m (circle size) | res = (res + k) % m |
|-----------------|---------------------|
| 1 | 0 |
| 2 | (0+2) % 2 = 0 |
| 3 | (0+2) % 3 = 2 |
| 4 | (2+2) % 4 = 0 |
| 5 | (0+2) % 5 = 2 |

Answer: `2 + 1 = 3` ✓ (simulation: 2, 4, 1, 5 out).

## Complexity

- **Time:** O(n), with one constant-time step per circle size.
- **Space:** O(1) iteratively. The recursive version uses O(n) stack.

## Edge Cases

- `n = 1`: the survivor is 1.
- `k = 1`: people leave in order 1, 2, …, so the survivor is `n`.
- `k > n`: the modulo handles it.
- 0-indexed vs 1-indexed output: remember the final `+1`.

## Tips & Tricks

- "Circle, remove every k-th, who is last" is **Josephus**. Memorise `J(n) = (J(n−1)+k) % n`.
- Derive it by asking where the survivor of the smaller circle sits after we shift labels by k.
- For `k = 2` there is a closed form: write `n = 2^m + L`, and the survivor is `2L + 1`.
- Common mistake: mixing 0-based recurrence with 1-based answers.
- Simulation with `queue` (rotate k−1, pop one) is a good fallback when you need the elimination **order**.

## Interview Follow-ups

- Output the full elimination order (use a queue, or an order-statistics tree for O(n log n)).
- Find the position you should stand in to be the **second-to-last** survivor.
- Very large n (10^18) with small k: the O(k log n) jumping version of the recurrence.
- Counting starts from a person other than 1 (rotate the answer).
