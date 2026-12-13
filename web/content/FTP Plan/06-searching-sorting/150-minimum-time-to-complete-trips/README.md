---
title: "Minimum time to complete trips"
number: 150
slug: 150-minimum-time-to-complete-trips
level: Core
difficulty: Medium
patterns: [binary-search-on-answer]
link: https://leetcode.com/problems/minimum-time-to-complete-trips/
---

## Problem

`time[i]` is how long bus `i` takes to complete one trip. Buses run in parallel and independently,
and each can make trips back to back. Return the **minimum time** `t` such that the buses complete
at least `totalTrips` trips in total.

- Input: `vector<int> time`, `int totalTrips`
- Output: `long long` minimum time

## Example

```text
Input:  time = [1,2,3], totalTrips = 5
Output: 3        (at t=3: 3 + 1 + 1 = 5 trips)

Input:  time = [2], totalTrips = 1
Output: 2
```

## Approach

At a given time `t`, bus `i` has finished `t / time[i]` trips, so total trips =
`Σ t / time[i]`. This only grows as `t` grows. Binary search for the **smallest t** where the
total is at least `totalTrips`.
Brute force: simulate t = 1, 2, 3, … and check each, O(answer · n). The answer can be up to 10¹⁴.

1. `lo = 1`, `hi = min(time) * totalTrips` (the fastest bus alone could do all the trips by then).
2. `trips(t) = Σ t / time[i]`. Stop summing early once the total reaches `totalTrips` (avoids overflow).
3. If `trips(mid) >= totalTrips`: `ans = mid`, `hi = mid - 1`; else `lo = mid + 1`.

## Dry Run

`time = [1,2,3]`, `totalTrips = 5`, lo = 1, hi = 1 × 5 = 5

| lo | hi | mid | trips = mid/1 + mid/2 + mid/3 | ≥ 5? | action |
|----|----|-----|-------------------------------|------|--------|
| 1 | 5 | 3 | 3 + 1 + 1 = 5 | yes | ans = 3, hi = 2 |
| 1 | 2 | 1 | 1 + 0 + 0 = 1 | no | lo = 2 |
| 2 | 2 | 2 | 2 + 1 + 0 = 3 | no | lo = 3 (stop) |

Answer: **3**.

## Complexity

- **Time:** O(n log(min(time) · totalTrips)). An O(n) count per step, with about 47 steps for 10¹⁴.
- **Space:** O(1).

## Edge Cases

- One bus: the answer is `time[0] * totalTrips`.
- `min(time) * totalTrips` can be up to 10⁷ × 10⁷ = 10¹⁴, so use `long long` for `t` and the sum.
- The trip sum can overflow even `long long` with many buses, so stop early once it reaches the target.
- `totalTrips = 1`: the answer is `min(time)`.

## Tips & Tricks

- Recognize it: "minimum time / speed / capacity such that some monotonic count reaches a target" means binary search on the answer.
- Same family: Koko Eating Bananas (LeetCode 875), Ship Packages (LeetCode 1011), Minimum Days for Bouquets (LeetCode 1482).
- A tight `hi` (min × trips) is nice but optional. Any value that is surely feasible works.
- Mistake: `int` for `mid` or for the sum, which overflows silently.

## Interview Follow-ups

- Koko Eating Bananas, where the count uses ceiling division instead of floor.
- Minimize the time to repair cars (LeetCode 2594): `t / r` becomes `sqrt(t / r)`.
- Each bus also needs a rest between trips (adjust the per-bus count formula).
- A heap-based simulation alternative: when is it better? (When totalTrips is small.)
