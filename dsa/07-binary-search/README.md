---
title: Binary Search
slug: binary-search
order: 7
week: "Week 5"
summary: Halve the search space at every step by exploiting sorted order or any monotonic yes/no condition, turning O(n) scans into O(log n).
---

## What & Why

Binary search finds a target in a **sorted** collection by repeatedly looking at the middle element
and throwing away the half that cannot contain the answer. With `n = 1,000,000` elements, linear
search may need a million comparisons; binary search needs about **20** (`log₂ 10⁶ ≈ 20`).

**Real-world analogy:** looking up a word in a paper dictionary. You open in the middle, see "M",
your word starts with "D", so you ignore the entire right half. Repeat.

But binary search is much bigger than "find x in a sorted array". The real idea is:

> If you can ask a **yes/no question** about an index (or a value) and the answers look like
> `no no no no YES YES YES` (monotonic), you can find the **first YES** in O(log n).

That unlocks "search on the answer" problems: minimum speed, minimum capacity, smallest divisor...

## Core Concepts

**Search space** — the range `[lo, hi]` that still may contain the answer.

**Mid** — always compute `mid = lo + (hi - lo) / 2` to avoid integer overflow of `lo + hi`.

**Invariant** — a statement that is true before every iteration, e.g. "if the target exists, it is
inside `[lo, hi]`". Choosing and maintaining the invariant is how you avoid off-by-one bugs.

```text
index:  0   1   2   3   4   5   6
value: -1   0   3   5   9  12  15      target = 9
        lo          mid         hi     a[3]=5 < 9 → lo = mid+1
                        lo  mid hi     a[5]=12 > 9 → hi = mid-1
                        lo=hi=mid      a[4]=9 == 9 → found at 4
```

**Monotonic predicate view:**

```text
index:     0   1   2   3   4   5   6
a[i]>=9:   F   F   F   F   T   T   T
                           ^ first true = lower_bound(9)
```

**Three common templates** (pick one and master it):

| Template | Loop | Range | Use for |
|---|---|---|---|
| Exact match | `while (lo <= hi)` | closed `[lo, hi]` | find index of target or -1 |
| Lower bound / first true | `while (lo < hi)`, `hi = mid` or `lo = mid + 1` | half-open-ish `[lo, hi]`, answer = lo | first index where predicate is true |
| Answer search | same as first-true but over values (speed, capacity) | `[minAns, maxAns]` | minimise / maximise a feasible value |

**STL helpers:** `lower_bound(first, last, x)` → first element `>= x`; `upper_bound` → first
element `> x`; `binary_search` → bool. `equal_range` → both.

## Operations & Complexity

| Operation | Time | Space | Notes |
|---|---|---|---|
| Linear search | O(n) | O(1) | works on unsorted data |
| Binary search (iterative) | O(log n) | O(1) | requires sorted / monotonic data |
| Binary search (recursive) | O(log n) | O(log n) | call stack depth |
| lower_bound / upper_bound | O(log n) | O(1) | random-access iterators |
| Search on answer | O(log(range) · cost(check)) | O(1) | e.g. Koko: O(n log maxPile) |
| Sorting first, then many searches | O(n log n + q log n) | O(1)–O(n) | worth it when q is large |

## Patterns & Templates

### Pattern 1: Exact match

**When to use:** sorted array, "return the index of target or -1".

```cpp
int search(const vector<int>& a, int target) {
    int lo = 0, hi = (int)a.size() - 1;
    while (lo <= hi) {                       // [lo, hi] non-empty
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == target) return mid;
        if (a[mid] < target) lo = mid + 1;   // target is to the right
        else hi = mid - 1;                   // target is to the left
    }
    return -1;
}
```

**Worked example:** `[-1,0,3,5,9,12]`, target 9 → mids 2 (3), 4 (9) → **4**.

### Pattern 2: First true (lower bound)

**When to use:** "first position ≥ x", "first bad version", "first index where condition holds".

```cpp
// returns first index in [lo, hi] where ok(i) is true; hi is an index assumed true (or n as sentinel)
int firstTrue(int lo, int hi, function<bool(int)> ok) {
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (ok(mid)) hi = mid;               // mid might be the answer, keep it
        else lo = mid + 1;                   // mid is false, discard it
    }
    return lo;
}
```

**Worked example:** `a = [1,2,2,2,3]`, `ok(i) = a[i] >= 2` → **1**; `ok(i) = a[i] > 2` → **4**
(so the count of 2s is 4 − 1 = 3).

### Pattern 3: Binary search on the answer

**When to use:** "minimum X such that it's possible to …" where "possible" is monotonic in X.

```cpp
long long lo = minPossible, hi = maxPossible;
while (lo < hi) {
    long long mid = lo + (hi - lo) / 2;
    if (feasible(mid)) hi = mid;   // mid works, try smaller
    else lo = mid + 1;             // mid fails, need bigger
}
return lo;
```

**Worked example (Koko):** piles `[3,6,7,11]`, `h = 8` → speeds 1..11; first feasible speed = **4**.

### Pattern 4: Modified binary search (rotated / peak)

**When to use:** array isn't fully sorted, but at each `mid` you can still prove **one half** is safe
to discard (one half of a rotated array is always sorted; the side of a rising slope has a peak).

```cpp
if (a[lo] <= a[mid]) {                 // left half sorted
    if (a[lo] <= t && t < a[mid]) hi = mid - 1; else lo = mid + 1;
} else {                               // right half sorted
    if (a[mid] < t && t <= a[hi]) lo = mid + 1; else hi = mid - 1;
}
```

## Common Pitfalls

- **Overflow:** `(lo + hi) / 2` can overflow `int`; use `lo + (hi - lo) / 2`.
- **Infinite loops:** with `while (lo < hi)` and `lo = mid`, use upper mid `lo + (hi - lo + 1) / 2`.
  Rule: if you assign `lo = mid`, round mid **up**; if you assign `hi = mid`, round **down**.
- **Mixing templates:** `while (lo <= hi)` goes with `hi = mid - 1`; `while (lo < hi)` goes with `hi = mid`.
- **Wrong initial bounds:** for "insert position" the answer can be `n`, so `hi = n`, not `n − 1`.
- **Forgetting the array must be sorted** (or the predicate monotonic).
- **Search-on-answer upper bound too small** or the feasibility check overflowing (use `long long`).
- **Duplicates** break some tricks (rotated array with duplicates needs `lo++` fallback → O(n) worst).

## Problems in this Topic

- [Binary Search](./problems/01-binary-search/) – the exact-match template on a closed interval.
- [Find First and Last Position of Element](./problems/02-first-last-position/) – two lower-bound searches: first `>= t` and first `> t`.
- [Search in Rotated Sorted Array](./problems/03-search-rotated-sorted-array/) – one half around `mid` is always sorted.
- [Find Peak Element](./problems/04-find-peak-element/) – move toward the rising neighbour.
- [Koko Eating Bananas](./problems/05-koko-eating-bananas/) – binary search on the answer (eating speed).

## Checklist

- [ ] I can write the exact-match binary search without bugs in under 2 minutes.
- [ ] I can explain the loop invariant of my template and why it terminates.
- [ ] I can implement lower_bound / upper_bound myself and use the STL versions.
- [ ] I can recognise a monotonic predicate hidden in a problem ("minimum speed such that…").
- [ ] I can solve rotated-array and peak-finding variants by reasoning about which half to discard.
- [ ] I avoid overflow in `mid` and in feasibility checks.
- [ ] I know binary search is O(log n) time and O(1) space iteratively.
