---
title: Sorting
slug: sorting
order: 6
week: "Week 6"
summary: Learn how the classic sorting algorithms work, how they compare on time, space, stability and in-place behaviour, and how sorting unlocks simpler solutions to other problems.
---

## What & Why

Sorting puts elements in a defined order (usually ascending). It is one of the most studied
problems in computer science because **so many other problems get easier once data is sorted**:
binary search, two pointers, merging intervals, finding duplicates, greedy scheduling, and more.

**Real-world analogy:** sorting a hand of playing cards. Some people pick each new card and slide it
into the right place (insertion sort). Others split the deck, sort each half, and merge them
(merge sort). Different strategies, different trade-offs.

In interviews you are rarely asked to "implement sort" for production use — you call `std::sort`.
But you **are** asked:

- how merge sort / quick sort work and their complexities,
- which sort is stable, in-place, best for nearly-sorted data, etc.,
- to adapt a sort's idea (partition → Sort Colors / Kth Largest; merge → Count Inversions).

## Core Concepts

**Comparison sort** — decides order only by comparing pairs (`a < b`). Any comparison sort needs
**Ω(n log n)** comparisons in the worst case (a decision tree with n! leaves has height ≥ log₂(n!)
≈ n log n).

**Non-comparison sort** — uses the values themselves as indices (counting, radix, bucket). Can beat
n log n when keys are small integers.

**Stable** — equal elements keep their original relative order.

```text
input  (sort by number):  (2,a) (1,b) (2,c) (1,d)
stable  result:           (1,b) (1,d) (2,a) (2,c)   ← b before d, a before c (preserved)
unstable result may be:   (1,d) (1,b) (2,c) (2,a)
```

Stability matters when you sort by multiple keys in passes (e.g., sort by name, then stable-sort by
age) and it's what makes radix sort work.

**In-place** — uses O(1) (or O(log n) for recursion) extra memory beyond the input.

**Adaptive** — runs faster on input that is already (nearly) sorted (insertion sort: O(n) on sorted).

**Inversion** — a pair `i < j` with `a[i] > a[j]`. Bubble and insertion sort do exactly one swap per
inversion, which is why they are O(n²) on reversed input.

### How each algorithm thinks (one-liners)

```text
Bubble     : repeatedly swap adjacent out-of-order pairs; the largest "bubbles" to the end.
Selection  : find the minimum of the unsorted part, swap it to the front.
Insertion  : take next element, shift bigger ones right, drop it into the gap.
Merge      : split in halves, sort each recursively, merge two sorted lists.
Quick      : pick a pivot, partition into < pivot | pivot | > pivot, recurse on both sides.
Heap       : build a max-heap, repeatedly swap the root (max) to the end and sift down.
Counting   : count occurrences of each key, then write keys back in order.
Radix      : stable-sort by each digit, least significant digit first.
```

### Comparison of major sorting algorithms

| Algorithm | Best | Average | Worst | Space | Stable? | In-place? | Notes |
|---|---|---|---|---|---|---|---|
| Bubble sort | O(n) | O(n²) | O(n²) | O(1) | Yes | Yes | O(n) best only with "no swaps → stop" flag |
| Selection sort | O(n²) | O(n²) | O(n²) | O(1) | No | Yes | Fewest swaps: at most n−1 |
| Insertion sort | O(n) | O(n²) | O(n²) | O(1) | Yes | Yes | Great for small / nearly sorted arrays; online |
| Merge sort | O(n log n) | O(n log n) | O(n log n) | O(n) | Yes | No | Predictable; best for linked lists & external sort |
| Quick sort | O(n log n) | O(n log n) | O(n²) | O(log n) avg stack | No | Yes | Fastest in practice; random pivot avoids worst case |
| Heap sort | O(n log n) | O(n log n) | O(n log n) | O(1) | No | Yes | Guaranteed n log n with O(1) space; poor cache use |
| Counting sort | O(n + k) | O(n + k) | O(n + k) | O(n + k) | Yes* | No | k = key range; only for small integer keys |
| Radix sort (LSD) | O(d·(n + b)) | O(d·(n + b)) | O(d·(n + b)) | O(n + b) | Yes | No | d digits, base b; uses a stable counting sort per digit |

\* Counting sort is stable when you build the output by iterating the input **from right to left**
with prefix-summed counts.

**What does C++ use?** `std::sort` is **introsort**: quick sort that switches to heap sort if the
recursion gets too deep (guaranteeing O(n log n)), and insertion sort for tiny ranges.
`std::stable_sort` is a merge sort. Python/Java (objects) use **TimSort** (merge + insertion, stable).

### Divide and conquer picture (merge sort)

```text
                [38 27 43 3 9 82 10]
               /                    \
        [38 27 43]               [3 9 82 10]
        /       \                 /        \
     [38]    [27 43]          [3 9]      [82 10]
              /   \           /   \       /   \
           [27]  [43]       [3]   [9]   [82]  [10]
              \   /           \   /       \   /
     [38]    [27 43]          [3 9]      [10 82]
        \       /                 \        /
        [27 38 43]               [3 9 10 82]
               \                    /
              [3 9 10 27 38 43 82]
```

Depth = log₂ n levels, each level merges n elements in total → O(n log n).

## Operations & Complexity

| Operation | Time | Space | Notes |
|---|---|---|---|
| `std::sort(v.begin(), v.end())` | O(n log n) | O(log n) | introsort, not stable |
| `std::stable_sort` | O(n log n) | O(n) | merge sort; O(n log² n) if no memory |
| `std::partial_sort` (top k) | O(n log k) | O(1) | heap-based |
| `std::nth_element` (kth element) | O(n) avg | O(1) | quickselect / introselect |
| Merge two sorted arrays | O(n + m) | O(n + m) | the "merge" step |
| Lomuto / Hoare partition | O(n) | O(1) | the "partition" step |
| Check if sorted (`is_sorted`) | O(n) | O(1) | |
| Sort with custom comparator | O(n log n · cmp) | O(log n) | comparator must be a strict weak ordering |

## Patterns & Templates

### Pattern 1: Use the library sort with a comparator

**When to use:** almost always in real interviews, unless asked to implement a sort.

```cpp
// sort intervals by start, ties by end descending
sort(v.begin(), v.end(), [](const vector<int>& a, const vector<int>& b) {
    if (a[0] != b[0]) return a[0] < b[0];
    return a[1] > b[1];          // must be strict: never return true for equal elements
});
```

**Worked example:** `[[1,3],[0,2],[1,5]]` → `[[0,2],[1,5],[1,3]]`.

### Pattern 2: Merge (two sorted sequences)

**When to use:** merge sort, merging sorted lists/arrays, counting inversions, external sorting.

```cpp
vector<int> mergeSorted(const vector<int>& a, const vector<int>& b) {
    vector<int> out; out.reserve(a.size() + b.size());
    size_t i = 0, j = 0;
    while (i < a.size() && j < b.size())
        out.push_back(a[i] <= b[j] ? a[i++] : b[j++]);   // <= keeps it stable
    while (i < a.size()) out.push_back(a[i++]);
    while (j < b.size()) out.push_back(b[j++]);
    return out;
}
```

**Worked example:** `[1,4,7] + [2,3,9]` → `[1,2,3,4,7,9]`.

### Pattern 3: Partition (Lomuto)

**When to use:** quick sort, quickselect (k-th largest), "move all X to one side".

```cpp
int partition(vector<int>& a, int lo, int hi) {
    int pivot = a[hi], i = lo;            // a[lo..i-1] < pivot
    for (int j = lo; j < hi; j++)
        if (a[j] < pivot) swap(a[i++], a[j]);
    swap(a[i], a[hi]);                    // pivot to its final position
    return i;
}
```

**Worked example:** `[7,2,1,6,8,5,3,4]`, pivot 4 → `[2,1,3,4,8,5,7,6]`, returns 3.

### Pattern 4: Counting sort / bucket by value

**When to use:** values in a small known range (0..k), e.g., grades, ages, colours (Sort Colors),
characters.

```cpp
void countingSort(vector<int>& a, int maxVal) {
    vector<int> cnt(maxVal + 1, 0);
    for (int x : a) cnt[x]++;
    int idx = 0;
    for (int v = 0; v <= maxVal; v++)
        while (cnt[v]--) a[idx++] = v;
}
```

**Worked example:** `[2,0,2,1,1,0]` with maxVal 2 → `[0,0,1,1,2,2]`.

### Pattern 5: Sort first, then solve

**When to use:** order doesn't matter in the answer, and sorting enables two pointers / greedy /
binary search (3Sum, Merge Intervals, Meeting Rooms, Assign Cookies). Costs O(n log n) up front.

## Common Pitfalls

- **Comparator not strict:** returning `a <= b` breaks strict weak ordering → undefined behaviour
  (crashes!) in `std::sort`. Always use `<`.
- **Quick sort worst case** on already-sorted input with first/last-element pivot → O(n²) and deep
  recursion. Use a random or median-of-three pivot.
- **Merge sort off-by-one** in `mid` and the `[lo, mid]`, `[mid+1, hi]` split → infinite recursion.
- **Assuming `std::sort` is stable** — it isn't. Use `stable_sort` when ties matter.
- **Counting sort with negatives / huge range** — shift by min, or don't use it.
- **Sorting copies of big objects** — sort indices or use `const&` in comparators.
- **Forgetting that sorting changes indices** — if you need original positions, sort pairs `(value, index)`.

## Problems in this Topic

- [Bubble Sort](./problems/01-bubble-sort/) – adjacent swaps; stop early if a pass makes no swaps.
- [Insertion Sort](./problems/02-insertion-sort/) – shift larger elements right and insert; O(n) on sorted input.
- [Merge Sort](./problems/03-merge-sort/) – divide, sort halves, merge; guaranteed O(n log n), stable.
- [Quick Sort](./problems/04-quick-sort/) – partition around a random pivot; average O(n log n), in-place.
- [Sort Colors](./problems/05-sort-colors/) – Dutch National Flag three-way partition in one pass.

## Checklist

- [ ] I can fill in the comparison table (best/avg/worst, space, stable, in-place) from memory.
- [ ] I can implement bubble, insertion, merge and quick sort without looking.
- [ ] I can explain why comparison sorts are Ω(n log n) and when counting/radix sort beat it.
- [ ] I can explain stability with an example and say which sorts are stable.
- [ ] I know quick sort's worst case, why it happens, and how random pivots fix it.
- [ ] I can write a correct custom comparator for `std::sort`.
- [ ] I can reuse "merge" and "partition" as building blocks in other problems.
