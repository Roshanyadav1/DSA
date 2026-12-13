---
title: Two Pointers – Interview Questions
type: interview
---

## Conceptual Questions

### Q1. What is the two-pointer technique and why is it O(n)?

Two indices traverse the data according to a rule that lets you discard candidates permanently.
Each pointer only moves in one direction and at most `n` times, so the total work is O(n), even
though conceptually you're considering O(n²) pairs.

### Q2. Why does Two Sum on a sorted array work with converging pointers?

If `a[l] + a[r] > target`, then `a[r]` plus any element ≥ `a[l]` is also too big, so `a[r]` can't be
part of any remaining answer — drop it (`r--`). Symmetrically for `< target` drop `a[l]`. Each step
eliminates one element without losing a valid pair.

### Q3. When would you choose hashing over two pointers?

When the array is **unsorted** and you need **original indices** (Two Sum), or when sorting is too
expensive or not allowed. Hashing: O(n) time, O(n) space. Two pointers on sorted data: O(n) time,
O(1) space (plus O(n log n) if you have to sort).

### Q4. How do you avoid duplicate triplets in 3Sum?

Sort first. Skip an anchor `i` if `a[i] == a[i−1]`. After finding a valid triplet, advance `l`
while `a[l] == a[l−1]` and decrease `r` while `a[r] == a[r+1]`. That way each distinct value
combination is reported exactly once without a `set`.

### Q5. In Container With Most Water, why move the shorter line?

Area = `min(h[l], h[r]) × width`. Moving inward always decreases width. If you move the taller line,
the min can't increase (it's still capped by the shorter one), so area can only shrink. Moving the
shorter line is the only move that *might* find a larger area.

### Q6. What is the read/write (slow/fast) pointer pattern?

A fast pointer scans every element; a slow pointer marks the end of the "kept" prefix. When the
fast pointer finds an element to keep, copy it to the slow position and advance. Used for in-place
removal, dedupe, and partition with O(1) extra space while preserving order.

### Q7. How does the Dutch National Flag algorithm work?

Three pointers `low`, `mid`, `high`: everything before `low` is 0, between `low` and `mid` is 1,
after `high` is 2. Look at `a[mid]`: 0 → swap with `low`, advance both; 1 → advance `mid`;
2 → swap with `high`, decrement `high` (don't advance `mid` — the swapped-in value is unchecked).

### Q8. What's the difference between two pointers and sliding window?

Sliding window *is* a same-direction two-pointer technique where the elements **between** the
pointers (the window) matter — you maintain an aggregate (sum, counts) as `r` expands and `l`
shrinks. Classic two pointers usually only cares about the elements **at** the pointers.

### Q9. How do you merge two sorted arrays in place when the first has extra space at the end?

Fill from the **back**: compare the largest unplaced elements of both arrays and write the bigger
one at the last free slot. Going backward never overwrites unread data. O(n + m) time, O(1) space.

### Q10. Can two pointers work on linked lists?

Yes — fast/slow pointers find the middle (fast moves 2, slow 1), detect cycles (Floyd), and find
the k-th node from the end (start fast k steps ahead).

## Coding Questions Asked Frequently

| Problem | Companies | Key idea |
|---|---|---|
| 3Sum | Meta, Amazon, Google, Microsoft | Sort + fix one + converging, skip dups |
| Container With Most Water | Amazon, Google, Meta, Bloomberg | Move the shorter wall |
| Trapping Rain Water | Amazon, Google, Goldman Sachs, Meta | Process side with smaller running max |
| Two Sum II | Amazon, Adobe | Converging on sorted |
| Sort Colors | Microsoft, Amazon, Meta | Dutch national flag |
| Merge Sorted Array | Meta, Microsoft, Bloomberg | Fill from the back |
| Remove Duplicates from Sorted Array | Google, Microsoft, Apple | Read/write pointers |
| Valid Palindrome | Meta, Microsoft | Converging with skips |

## How to Talk Through It

- Say **why** the pointer move is safe: "Since the array is sorted, if the sum is too large, no pair using `r` can work, so I discard it."
- Mention whether sorting is allowed and its O(n log n) cost; if indices are needed, discuss hashing instead.
- State the **loop invariant** (e.g. "everything before `w` is deduplicated").
- Walk through a **duplicate-heavy** example (`[0,0,0,0]` for 3Sum) to show correctness.
- Finish with complexity: "each pointer moves at most n times → O(n), O(1) extra space."
