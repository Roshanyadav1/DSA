---
title: Arrays
slug: arrays
order: 1
week: "Week 1-2"
summary: Contiguous memory with O(1) indexing — master traversal, prefix sums, Kadane's algorithm, in-place tricks and interval handling.
---

## What & Why

An **array** is a row of numbered boxes placed side by side in memory. Because every box has the
same size and they are contiguous, the address of box `i` is simply
`base + i × sizeof(element)` — so jumping to *any* index is **O(1)**.

**Analogy:** houses on a street with consecutive house numbers. If you know where house 0 is and
every plot is 10 m wide, house 37 is exactly 370 m away — no need to walk past the others. But
building a new house *between* 12 and 13 means shifting every house after it.

Arrays are the foundation of almost every other structure (strings, heaps, hash tables,
dynamic programming tables, adjacency lists) and the most frequently asked interview topic.

## Core Concepts

### Memory layout

```
 vector<int> a = {7, 2, 9, 4};

 index:      0        1        2        3
          +--------+--------+--------+--------+
 a:       |   7    |   2    |   9    |   4    |
          +--------+--------+--------+--------+
 address: 1000     1004     1008     1012        (int = 4 bytes)

 &a[i] = 1000 + 4*i   ->  O(1) random access
```

Contiguity also makes arrays **cache-friendly**: reading `a[i]` pulls neighbours into the CPU cache,
so linear scans are extremely fast in practice.

### Static vs dynamic arrays

| | C array `int a[100]` | `std::array<int,100>` | `std::vector<int>` |
|---|---|---|---|
| Size | fixed at compile time | fixed at compile time | grows at runtime |
| Lives on | stack (or global) | stack | heap |
| Knows its size | no | `.size()` | `.size()` |
| Interview use | rare | rare | **default choice** |

`vector` keeps `size` (elements used) and `capacity` (allocated). When full, it allocates ~2×
capacity and moves elements → `push_back` is **amortised O(1)**.

### Terminology

- **Subarray:** contiguous slice `a[i..j]`. There are `n(n+1)/2` of them.
- **Subsequence:** elements in order but not necessarily contiguous. There are `2ⁿ`.
- **Prefix:** `a[0..i]`; **suffix:** `a[i..n-1]`.
- **In-place:** modifies the input using O(1) extra space.

### 2D arrays

```
 vector<vector<int>> g(3, vector<int>(4));   // 3 rows, 4 cols
        c0  c1  c2  c3
   r0 [  .   .   .   . ]
   r1 [  .   .   X   . ]   g[1][2] = X
   r2 [  .   .   .   . ]
 Neighbours of (r, c): (r-1,c) (r+1,c) (r,c-1) (r,c+1)  -> always bounds-check!
```

## Operations & Complexity

| Operation | Time | Space | Notes |
|---|---|---|---|
| Access `a[i]` | O(1) | O(1) | address arithmetic |
| Update `a[i] = x` | O(1) | O(1) | |
| Search (unsorted) | O(n) | O(1) | linear scan |
| Search (sorted) | O(log n) | O(1) | binary search |
| `push_back` / `pop_back` | O(1) amortised | O(1) | end of vector |
| Insert / erase at index i | O(n) | O(1) | shifts n − i elements |
| Insert at front | O(n) | O(1) | use `deque` if frequent |
| Sort | O(n log n) | O(log n) | `std::sort` |
| Build prefix sums | O(n) | O(n) | then any range sum in O(1) |
| Reverse (in place) | O(n) | O(1) | `std::reverse` or two pointers |

## Patterns & Templates

### Pattern 1: Prefix Sum

**When to use:** many "sum of range `[l, r]`" queries on a fixed array; subarray sums equal to K
(with hashing); 2D region sums.

```cpp
// pre[i] = sum of a[0..i-1]; pre has n+1 entries, pre[0] = 0
vector<long long> pre(n + 1, 0);
for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];
long long rangeSum(int l, int r) { return pre[r + 1] - pre[l]; } // inclusive l..r
```

**Worked example:** `a = [3, 1, 4, 1, 5]` → `pre = [0, 3, 4, 8, 9, 14]`.
Sum of `a[1..3]` = `pre[4] - pre[1]` = `9 - 3` = **6** (= 1 + 4 + 1 ✓).

```
 a   :     3   1   4   1   5
 pre : 0   3   4   8   9   14
           ^           ^
         pre[1]      pre[4]     -> 9 - 3 = 6
```

### Pattern 2: Kadane's Algorithm (max subarray sum)

**When to use:** "maximum (or minimum) sum/product of a contiguous subarray". Clue words:
*contiguous*, *maximum sum*.

```cpp
long long best = a[0], cur = a[0];
for (int i = 1; i < n; i++) {
    cur = max((long long)a[i], cur + a[i]); // extend the previous run or restart here
    best = max(best, cur);
}
```

**Worked example:** `[-2, 1, -3, 4, -1, 2, 1, -5, 4]` → `cur` goes
`-2, 1, -2, 4, 3, 5, 6, 1, 5` → best = **6** (subarray `[4, -1, 2, 1]`).

### Pattern 3: In-place Overwrite with a Write Pointer

**When to use:** remove/move elements while keeping order, O(1) space (Move Zeroes, Remove
Element, Remove Duplicates).

```cpp
int w = 0;                                  // next position to write a "kept" element
for (int r = 0; r < n; r++)
    if (keep(a[r])) a[w++] = a[r];          // compact kept items to the front
// a[0..w-1] now holds the kept items in original order
```

**Worked example:** remove zeros from `[0,1,0,3,12]` → after loop `a = [1,3,12,3,12]`, `w = 3`;
fill `a[3..]` with 0 → `[1,3,12,0,0]`.

### Pattern 4: Reversal Trick

**When to use:** rotate an array by k in place; reverse words.

```cpp
k %= n;
reverse(a.begin(), a.end());          // whole array
reverse(a.begin(), a.begin() + k);    // first k
reverse(a.begin() + k, a.end());      // rest
```

**Worked example:** rotate `[1,2,3,4,5,6,7]` right by 3 → reverse all `[7,6,5,4,3,2,1]` →
reverse first 3 `[5,6,7,4,3,2,1]` → reverse rest `[5,6,7,1,2,3,4]` ✓.

### Pattern 5: Running Min/Max (one pass)

**When to use:** "best pair `i < j`" where the answer depends on the best value *seen so far*
(Best Time to Buy and Sell Stock, max difference).

```cpp
int minSoFar = INT_MAX, best = 0;
for (int x : a) {
    minSoFar = min(minSoFar, x);   // best "buy" up to now
    best = max(best, x - minSoFar); // sell today
}
```

### Pattern 6: Sort + Sweep (intervals)

**When to use:** overlapping intervals, meeting rooms, merge ranges.

```cpp
sort(iv.begin(), iv.end());                     // by start
vector<vector<int>> res;
for (auto& cur : iv) {
    if (res.empty() || res.back()[1] < cur[0]) res.push_back(cur); // no overlap
    else res.back()[1] = max(res.back()[1], cur[1]);                // merge
}
```

## Common Pitfalls

- **Off-by-one** in loops and ranges — decide early whether `r` is inclusive or exclusive.
- **Out-of-bounds** access (`a[i+1]` when `i = n-1`) is undefined behaviour, not an exception.
- **`(int)a.size() - 1`** — without the cast an empty vector gives a huge unsigned number.
- **Overflow in sums** — prefix sums of 10⁵ values up to 10⁹ need `long long`.
- **Kadane with all negatives** — initialise with `a[0]`, not 0.
- **Rotate with k > n** — always `k %= n`.
- **Erasing inside a loop** (`v.erase(v.begin()+i)`) is O(n) each → O(n²) overall; use write pointer.
- **Passing vectors by value** to helper functions copies them.

## Problems in this Topic

- [01 – Range Sum Query](./problems/01-range-sum-query/) — prefix sums turn each query into O(1).
- [02 – Move Zeroes](./problems/02-move-zeroes/) — write pointer for non-zeros, then fill zeros.
- [03 – Best Time to Buy and Sell Stock](./problems/03-best-time-to-buy-sell-stock/) — track the minimum price so far.
- [04 – Maximum Subarray](./problems/04-maximum-subarray/) — Kadane: extend or restart at every index.
- [05 – Rotate Array](./problems/05-rotate-array/) — three reversals, O(1) space.
- [06 – Merge Intervals](./problems/06-merge-intervals/) — sort by start, extend the last merged interval.

## Checklist

- [ ] I can explain why array indexing is O(1) and insertion in the middle is O(n).
- [ ] I can explain amortised O(1) `push_back`.
- [ ] I can build a prefix-sum array and answer range sums without off-by-one errors.
- [ ] I can write Kadane's algorithm from memory and handle all-negative arrays.
- [ ] I can rotate an array in place using three reversals.
- [ ] I can compact elements in place with a write pointer.
- [ ] I can merge overlapping intervals after sorting.
- [ ] I recognise when to use `long long` for sums.
