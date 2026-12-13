---
title: Merge Intervals
slug: merge-intervals
difficulty: Medium
order: 6
patterns: [array, sorting, intervals]
companies: [Google, Meta, Amazon, Microsoft, Bloomberg]
leetcode: https://leetcode.com/problems/merge-intervals/
---

## Problem

Given a list of intervals `[start, end]`, merge all overlapping intervals and return the
non-overlapping intervals that cover exactly the same points. Intervals that merely touch
(`[1,4]` and `[4,5]`) count as overlapping.

## Examples

```text
Input:  intervals = [[1,3],[2,6],[8,10],[15,18]]
Output: [[1,6],[8,10],[15,18]]
Explanation: [1,3] and [2,6] overlap -> [1,6].
```

```text
Input:  intervals = [[1,4],[4,5]]
Output: [[1,5]]
Explanation: they touch at 4.
```

```text
Input:  intervals = [[4,7],[1,4]]
Output: [[1,7]]
Explanation: input is not sorted — sort first.
```

## Constraints

- `1 ≤ intervals.length ≤ 10⁴`
- `0 ≤ start ≤ end ≤ 10⁴`

## Intuition

If intervals are **sorted by start**, any interval that overlaps the current merged block must
come right after it — you never have to look back further than the last merged interval.

```
 sorted:   [1-----3]
              [2--------6]
                              [8---10]
                                          [15---18]
 number line: 1  2  3  4  5  6  7  8  9  10 ... 15 ... 18

 merged:   [1--------------6] [8---10]    [15---18]
```

Two intervals `[a, b]` (earlier) and `[c, d]` (later, `c ≥ a`) overlap iff `c ≤ b`. Then the merged
interval is `[a, max(b, d)]` — `max` matters because `[1,10]` fully contains `[2,3]`.

## Approach 1: Brute Force

For each interval, compare with every other; whenever two overlap, merge them and restart.
O(n²) (or worse with repeated restarts). Alternatively mark covered points on a number line —
O(range), only works for small integer coordinates and breaks the "touching" semantics.

## Approach 2: Optimal

1. Sort intervals by start (`sort` on `vector<vector<int>>` sorts lexicographically).
2. Create empty `res`.
3. For each interval `cur`:
   - If `res` is empty or `res.back()[1] < cur[0]` → no overlap, push `cur`.
   - Else → overlap, set `res.back()[1] = max(res.back()[1], cur[1])`.
4. Return `res`.

## Dry Run

`intervals = [[1,3],[2,6],[8,10],[15,18]]` (already sorted)

| Step | cur | res.back() before | overlap? (`back.end ≥ cur.start`) | res after |
|---|---|---|---|---|
| 1 | [1,3] | — | res empty → push | [[1,3]] |
| 2 | [2,6] | [1,3] | 3 ≥ 2 ✓ → end = max(3,6) | [[1,6]] |
| 3 | [8,10] | [1,6] | 6 ≥ 8 ✗ → push | [[1,6],[8,10]] |
| 4 | [15,18] | [8,10] | 10 ≥ 15 ✗ → push | [[1,6],[8,10],[15,18]] |

## Complexity

- **Time:** O(n log n) for sorting + O(n) sweep = **O(n log n)**.
- **Space:** O(n) for the output (O(log n) extra for sort's recursion).

## Edge Cases

- Single interval → returned as is.
- Touching intervals `[1,4],[4,5]` → merged (use `<` not `<=` in the no-overlap check).
- Nested intervals `[1,10],[2,3]` → `max` keeps end at 10.
- Unsorted input → must sort first.

## Follow-ups & Interview Tips

- **Insert Interval** (input already sorted) → O(n) without sorting.
- **Meeting Rooms II** (min rooms) → sort starts and ends separately or use a min-heap of end times.
- **Non-overlapping Intervals** (min removals) → greedy, sort by **end**.
- If intervals stream in, keep a `map<int,int>` (start → end) and merge on insert.
- Say explicitly *why* sorting makes a single pass sufficient.

## Related Problems

- [Insert Interval](https://leetcode.com/problems/insert-interval/)
- [Non-overlapping Intervals](https://leetcode.com/problems/non-overlapping-intervals/)
- [Meeting Rooms II](https://leetcode.com/problems/meeting-rooms-ii/)
- [Interval List Intersections](https://leetcode.com/problems/interval-list-intersections/)
