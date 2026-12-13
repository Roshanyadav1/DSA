---
title: Arrays – Interview Questions
type: interview
---

## Conceptual Questions

### Q1. Why is accessing `a[i]` O(1)?

Elements are contiguous and equal-sized, so the address is `base + i * sizeof(T)` — one
multiplication and one addition regardless of `n`. No traversal is needed.

### Q2. Why is inserting into the middle of an array O(n)?

Every element after the insertion point must shift one slot right to keep the array contiguous.
In the worst case (insert at index 0) that's `n` moves.

### Q3. How does `std::vector` grow, and why is `push_back` amortised O(1)?

When `size == capacity`, it allocates a larger buffer (≈1.5–2× depending on the library), moves the
elements, and frees the old buffer. Copies happen at sizes 1, 2, 4, …, n, totalling < 2n, so
the average cost per push is constant. Call `reserve(n)` if you know the final size.

### Q4. What is the difference between a subarray and a subsequence?

A subarray is contiguous (`n(n+1)/2` of them); a subsequence keeps relative order but can skip
elements (`2ⁿ` of them). "Maximum subarray" → Kadane; "longest increasing subsequence" → DP.

### Q5. What is a prefix sum and when would you use it?

`pre[i]` = sum of the first `i` elements. Any range sum becomes `pre[r+1] - pre[l]` in O(1) after
O(n) preprocessing. Use it for repeated range queries, and combine it with a hash map to count
subarrays with a given sum.

### Q6. Explain Kadane's algorithm in one sentence.

At each index the best subarray ending here is either the element alone or the element appended to
the best subarray ending at the previous index: `cur = max(a[i], cur + a[i])`; the answer is the
maximum `cur` seen.

### Q7. How do you rotate an array by k in O(1) extra space?

Reverse the whole array, then reverse the first `k` elements and the remaining `n - k` (for a right
rotation, after `k %= n`). Each element moves twice → O(n).

### Q8. Arrays vs linked lists?

| | Array | Linked list |
|---|---|---|
| Access by index | O(1) | O(n) |
| Insert/delete at known position | O(n) | O(1) |
| Memory | contiguous, cache-friendly | scattered, extra pointer per node |

Arrays are almost always faster in practice due to caching unless you need many middle insertions.

### Q9. How do you find a duplicate or missing number in O(1) space?

When values are in `1..n`, use the array itself as a hash: mark index `|x|-1` negative, or use
cyclic sort (place `x` at index `x-1`). Alternatively math (`n(n+1)/2 - sum`) or XOR.

### Q10. What does "in-place" mean and what are the trade-offs?

The algorithm uses O(1) extra memory by modifying the input. It saves memory but destroys the
original data — ask the interviewer whether mutating the input is allowed.

## Coding Questions Asked Frequently

| Problem | Companies | Key idea |
|---|---|---|
| Two Sum | Amazon, Google, Meta, Apple | Hash map of complement → index |
| Maximum Subarray | Amazon, Microsoft, LinkedIn | Kadane |
| Best Time to Buy and Sell Stock | Amazon, Meta, Bloomberg | Running min |
| Merge Intervals | Google, Meta, Amazon | Sort by start + sweep |
| Product of Array Except Self | Amazon, Meta, Apple | Prefix × suffix products |
| Rotate Array | Microsoft, Amazon | Three reversals |
| Move Zeroes | Meta, Bloomberg | Write pointer |
| First Missing Positive | Amazon, Google | Index-as-hash / cyclic sort |

## How to Talk Through It

- **Clarify first:** can the array be empty? negatives? duplicates? sorted? may I modify it? range of values (overflow)?
- **State brute force** (usually O(n²) over all pairs/subarrays), then say what repeated work you'll remove (prefix sums, running min, Kadane).
- **Name the pattern** out loud — "this is a Kadane-style extend-or-restart problem".
- **Dry run on the given example** before saying "done"; walk through indices explicitly.
- **Finish with complexity and edge cases:** single element, all negative, all equal, k > n.
