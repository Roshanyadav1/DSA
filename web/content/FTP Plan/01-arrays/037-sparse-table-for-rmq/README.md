---
title: "Sparse table for RMQ"
number: 37
slug: 037-sparse-table-for-rmq
level: Advanced
difficulty: Medium
patterns: [sparse-table, range-query, dynamic-programming]
link: https://www.geeksforgeeks.org/problems/range-minimum-query/1
---

## Problem

Given a **static** array `arr` of `n` integers and many queries `(l, r)`, return the minimum of
`arr[l..r]` (inclusive) for each query. Build a **sparse table** so that each query is O(1).

- Input: the array, then a list of 0-indexed queries `(l, r)` with `l <= r`.
- Output: one minimum per query.

## Example

```text
Input:  arr = [7, 2, 3, 0, 5, 10, 3, 12, 18]
        queries = (0, 4), (4, 7), (7, 8)
Output: 0, 3, 12
```

## Approach

**Brute force:** scan `l..r` for each query, O(n) per query (O(n·q) total).

**Intuition:** precompute the minimum of every block whose length is a **power of two**:
`st[j][i] = min(arr[i .. i + 2^j − 1])`. A block of length `2^j` is two blocks of length `2^(j−1)`,
so the table fills like DP. Any range `[l, r]` of length `len` is covered by **two overlapping**
blocks of length `2^k` (with `k = floor(log2(len))`), one starting at `l` and one ending at `r`.
Overlap is harmless because `min` is **idempotent** (`min(x, x) = x`).

1. `st[0][i] = arr[i]`.
2. For `j = 1..LOG`, for each `i` with `i + 2^j <= n`:
   `st[j][i] = min(st[j−1][i], st[j−1][i + 2^(j−1)])`.
3. Precompute `lg[len]` (floor log2) for `len = 1..n`.
4. Query: `k = lg[r − l + 1]`, answer `min(st[k][l], st[k][r − 2^k + 1])`.

## Dry Run

Table for `arr = [7, 2, 3, 0, 5, 10, 3, 12, 18]` (column = start index `i`):

| j (len) | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---------|---|---|---|---|---|---|---|---|---|
| 0 (1) | 7 | 2 | 3 | 0 | 5 | 10 | 3 | 12 | 18 |
| 1 (2) | 2 | 2 | 0 | 0 | 5 | 3 | 3 | 12 | |
| 2 (4) | 0 | 0 | 0 | 0 | 3 | 3 | | | |
| 3 (8) | 0 | 0 | | | | | | | |

| Query | len | k | blocks | answer |
|-------|-----|---|--------|--------|
| (0, 4) | 5 | 2 | st[2][0]=0, st[2][1]=0 | 0 |
| (4, 7) | 4 | 2 | st[2][4]=3, st[2][4]=3 | 3 |
| (7, 8) | 2 | 1 | st[1][7]=12, st[1][7]=12 | 12 |

## Complexity

- **Time:** O(n log n) to build, O(1) per query.
- **Space:** O(n log n) for the table.

## Edge Cases

- `l == r`: `k = 0`, both blocks are `arr[l]`.
- Query covering the whole array: two blocks of the largest power of two.
- `n == 1`: table has a single row.
- Array **updates**: a sparse table cannot handle them; rebuild or use a segment tree.

## Tips & Tricks

- "Static array + many range min/max/gcd queries" → **sparse table** (O(1) query).
- O(1) queries only work for **idempotent** operations (min, max, gcd, AND, OR). For **sum**, overlap
  double-counts; you'd need O(log n) disjoint blocks (or just prefix sums).
- Precompute `lg[]` instead of calling `log2` (floating point and slower).
- Common mistake: the second block starts at `r − 2^k + 1`, not `r − 2^k`.
- Memory trick: `st[j][i] = min(st[j−1][i], st[j−1][i + half])`; picture two halves.

## Interview Follow-ups

- Range **maximum** or **GCD** queries (same table, different operator).
- Supporting point updates → segment tree / Fenwick tree (O(log n) per op).
- LCA in a tree via Euler tour + RMQ on depths.
- Sparse table vs segment tree trade-offs (build time, memory, updates).
