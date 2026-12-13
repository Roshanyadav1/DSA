---
title: Sorting – Interview Questions
type: interview
---

## Conceptual Questions

### Q1. What does it mean for a sort to be stable? Name stable and unstable sorts.
A stable sort keeps equal elements in their original relative order. **Stable:** bubble, insertion,
merge, counting, radix, TimSort. **Unstable:** selection, quick, heap (and `std::sort`).

### Q2. Why can't comparison-based sorting be faster than O(n log n)?
A comparison sort is a binary decision tree whose leaves are the n! possible orderings. A binary
tree with n! leaves has height at least log₂(n!) = Θ(n log n), so some input needs that many
comparisons.

### Q3. Merge sort vs quick sort — which would you choose?
Quick sort: in-place, cache-friendly, usually faster in practice, but O(n²) worst case and unstable.
Merge sort: guaranteed O(n log n) and stable, but needs O(n) extra memory for arrays. Choose merge
sort for linked lists, external sorting (data on disk) or when stability is required; quick sort
(introsort) for general in-memory arrays.

### Q4. When does quick sort hit O(n²), and how do you prevent it?
When pivots are consistently the smallest/largest element — e.g., last-element pivot on sorted
input — so partitions are size n−1 and 0. Prevent with a random pivot, median-of-three, or
introsort's fallback to heap sort. Many duplicates also hurt Lomuto; use 3-way partitioning.

### Q5. Which sort is best for a nearly sorted array?
Insertion sort: it does O(n + inversions) work, so O(n) when almost sorted. This is why TimSort and
introsort use insertion sort for small or nearly-sorted runs.

### Q6. Which sort minimises the number of swaps/writes?
Selection sort — at most n−1 swaps. Useful when writes are expensive (e.g., flash memory).
(Cycle sort achieves the theoretical minimum number of writes.)

### Q7. How does counting sort work and when can you use it?
Count occurrences of each key in an array of size k (the key range), prefix-sum the counts to get
positions, and place elements. O(n + k) time and space; only practical when keys are integers in a
small range.

### Q8. How does radix sort achieve linear time?
It sorts by one digit at a time (least significant first) using a stable sort (counting sort) per
digit. With d digits and base b it's O(d·(n + b)); for fixed-width integers d is constant.

### Q9. What sorting algorithm does `std::sort` use?
Introsort: quick sort with median-of-three pivots, switching to heap sort when recursion depth
exceeds ~2·log n (guaranteeing O(n log n)), and insertion sort for small partitions.
`std::stable_sort` uses merge sort.

### Q10. Why is merge sort preferred for linked lists?
Linked lists lack random access (bad for quick sort's partition and heap sort), but merging two
lists needs only pointer re-linking — O(1) extra space besides recursion — and splitting can be
done with slow/fast pointers.

### Q11. What is quickselect?
Quick sort's partition used to find the k-th smallest element: after partitioning, recurse only
into the side containing index k. Average O(n), worst O(n²) (random pivot makes this unlikely).

### Q12. What is a strict weak ordering and why does it matter?
The comparator must be irreflexive (`cmp(a,a)` is false), asymmetric and transitive. Using `<=`
violates irreflexivity and can make `std::sort` read out of bounds or crash.

## Coding Questions Asked Frequently

| Problem | Companies | Key idea |
|---|---|---|
| Sort Colors | Microsoft, Amazon, Meta | Dutch National Flag, one pass |
| Kth Largest Element in an Array | Meta, Amazon, Google, LinkedIn | Quickselect or min-heap of size k |
| Merge Intervals | Google, Meta, Amazon, Bloomberg | Sort by start, merge overlapping |
| Merge Sorted Array | Meta, Microsoft, Apple | Merge from the back |
| Sort List | Meta, Microsoft, ByteDance | Merge sort on linked list |
| Count Inversions | Flipkart, Amazon, Adobe | Count during merge step |
| Largest Number | Amazon, Microsoft | Comparator `a+b > b+a` |

## How to Talk Through It

1. **Ask about constraints first:** size of n, range of values (counting sort possible?), stability
   needed?, memory limits?, nearly sorted?
2. **State the choice and the trade-off:** "I'll use merge sort because I need stability and a
   guaranteed O(n log n); the cost is O(n) extra space."
3. **When implementing quick sort, mention the pivot strategy** and the worst case unprompted.
4. **Name the building block** you're reusing: "this is just the partition step of quick sort" or
   "I'll count inversions inside the merge step."
5. **Trace a small example** (5–6 elements) showing the array after each pass/partition/merge.
6. **In real code use `std::sort`** — say so; implement by hand only when asked.
