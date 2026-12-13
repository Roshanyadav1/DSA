---
title: Binary Search – Interview Questions
type: interview
---

## Conceptual Questions

### Q1. What is the precondition for binary search?
The search space must be **monotonic** with respect to the question you ask: a sorted array for
value lookup, or more generally a predicate that is `false…false true…true`. Without that, you
can't safely discard half the range.

### Q2. Why is binary search O(log n)?
Each iteration halves the range: n → n/2 → n/4 → … → 1. The number of halvings is ⌈log₂ n⌉,
so ~30 steps for 10⁹ elements.

### Q3. Why write `mid = lo + (hi - lo) / 2` instead of `(lo + hi) / 2`?
`lo + hi` can overflow a 32-bit int when both are large (e.g., > 2³⁰). `hi − lo` never overflows
for valid indices.

### Q4. What is the difference between `while (lo <= hi)` and `while (lo < hi)`?
`lo <= hi` works on a closed interval and stops when it's empty — natural for exact match, with
`lo = mid + 1` / `hi = mid − 1`. `lo < hi` stops when one candidate is left — natural for "first
true" with `hi = mid` / `lo = mid + 1`, returning `lo`.

### Q5. How do you avoid an infinite loop?
Make sure the range shrinks every iteration. If you ever do `lo = mid`, compute the upper mid
`lo + (hi − lo + 1) / 2`, otherwise with `hi = lo + 1` you'd get `mid = lo` forever.

### Q6. What do `lower_bound` and `upper_bound` return?
`lower_bound(x)` → iterator to the first element `>= x`; `upper_bound(x)` → first element `> x`.
Their difference is the count of `x`. Both return `end()` if no such element.

### Q7. What is "binary search on the answer"?
Instead of searching an array, search the range of possible answers (speed, capacity, distance).
For a candidate `mid`, run a feasibility check; if feasibility is monotonic (feasible at `mid` ⇒
feasible at all larger values), binary search finds the minimum feasible value in
O(log(range) · check).

### Q8. How does binary search work on a rotated sorted array?
At any `mid`, at least one half (`[lo, mid]` or `[mid, hi]`) is sorted. Check whether the target lies
inside the sorted half's range; if yes go there, else go to the other half.

### Q9. Can binary search work on unsorted data?
Sometimes — when another monotonic property exists. Find Peak Element works on unsorted arrays
because moving toward a larger neighbour guarantees a peak on that side.

### Q10. Iterative vs recursive binary search?
Both are O(log n) time. Iterative uses O(1) space; recursive uses O(log n) stack. Prefer iterative
in interviews.

### Q11. How does binary search behave with duplicates?
Exact-match returns *some* occurrence. To get first/last occurrence, use lower/upper bound.
In rotated arrays, duplicates can make it impossible to tell which half is sorted
(`a[lo] == a[mid] == a[hi]`), degrading to O(n) worst case.

## Coding Questions Asked Frequently

| Problem | Companies | Key idea |
|---|---|---|
| Search in Rotated Sorted Array | Meta, Amazon, Microsoft, LinkedIn | Decide which half is sorted |
| Find First and Last Position | Meta, Amazon, Google | lower_bound + upper_bound − 1 |
| Median of Two Sorted Arrays | Google, Amazon, Apple, Goldman Sachs | Binary search the partition |
| Koko Eating Bananas | Airbnb, Google, Amazon | Search on answer, `ceil(p/k)` hours |
| Capacity To Ship Packages | Amazon, Flipkart | Search on answer, greedy check |
| Find Peak Element | Meta, Google, Microsoft | Follow the rising slope |
| Search a 2D Matrix | Amazon, Microsoft | Map 1D index to (row, col) |

## How to Talk Through It

1. **Spot the signal:** "sorted", "O(log n) required", "minimum/maximum value such that…".
2. **State the predicate/invariant** before coding: "I'll maintain that the answer is in `[lo, hi]`"
   or "`ok(x)` is false then true; I'm finding the first true."
3. **Pick one template and say why** (closed interval for exact match; `lo < hi` for first-true).
4. **Walk through a 3–5 element example** showing `lo`, `mid`, `hi` per step.
5. **Test edge cases out loud:** empty array, one element, target smaller than all / larger than
   all, all duplicates.
6. For search-on-answer, **clearly define bounds** (`lo` = smallest possible answer, `hi` = one that
   surely works) and the check's complexity.
