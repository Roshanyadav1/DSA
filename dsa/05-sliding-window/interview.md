---
title: Sliding Window – Interview Questions
type: interview
---

## Conceptual Questions

### Q1. What is the sliding window technique?
It is a way to process all contiguous subarrays/substrings by maintaining a window `[left, right]`
and a summary ("state") of it. When the window moves, only the entering and leaving elements
change the state, so each step is O(1) and the full scan is O(n) instead of O(n²).

### Q2. What is the difference between a fixed and a variable window?
A fixed window always has size `k`, so `left = right - k + 1` and both ends move together.
A variable window lets `right` expand every step and moves `left` only when needed to restore
(or exploit) validity — used for "longest" or "shortest" subarray questions.

### Q3. Why is a variable window O(n) even though it has a nested while loop?
Because `left` never moves backwards. Over the whole run `right` moves n times and `left` moves
at most n times, so the total work is ≤ 2n — this is amortized analysis.

### Q4. When does sliding window NOT work?
When the validity condition isn't monotonic. Example: "subarray sum equals k" with negative
numbers — shrinking the window may *increase* the sum, so you can't decide which pointer to move.
Use prefix sums + a hash map there.

### Q5. How do you decide where to update the answer?
For **longest** valid windows: shrink until valid, then update (`best = max(best, len)`).
For **shortest** valid windows: while the window is valid, update (`best = min(best, len)`)
and then shrink.

### Q6. How do you handle "exactly K" constraints (e.g., exactly K distinct)?
Count windows with **at most K** and subtract windows with **at most K−1**:
`exactly(K) = atMost(K) − atMost(K−1)`. "At most" is monotonic, "exactly" is not.

### Q7. How do you count the number of valid subarrays instead of the longest one?
For every `right`, after shrinking to the smallest valid `left`, all subarrays ending at `right`
and starting in `[left, right]` are valid → add `right - left + 1`.

### Q8. What data structures are typically used for window state?
Running sum (int/long), frequency array `int cnt[26]` or `unordered_map`, a set for "distinct",
a monotonic deque for max/min, and a multiset or two heaps for median.

### Q9. Why does the monotonic deque store indices instead of values?
We need to know when the front element has left the window (`index <= i - k`). Values alone
can't tell us that, especially with duplicates.

### Q10. Compare sliding window with two pointers.
Sliding window is a special case of two pointers where both pointers move in the **same
direction** and the elements between them form the window. Classic two pointers (e.g., Two Sum II)
often move from **opposite ends** toward each other.

## Coding Questions Asked Frequently

| Problem | Companies | Key idea |
|---|---|---|
| Longest Substring Without Repeating Characters | Amazon, Google, Microsoft, Meta, Bloomberg | Variable window + last-seen index |
| Minimum Window Substring | Meta, Google, Amazon, Uber | Shortest window, `formed == required` counter |
| Sliding Window Maximum | Amazon, Google, Microsoft | Monotonic decreasing deque |
| Longest Repeating Character Replacement | Google, Amazon | `len - maxFreq <= k` |
| Permutation in String / Find All Anagrams | Microsoft, Amazon, Meta | Fixed window frequency match |
| Minimum Size Subarray Sum | Goldman Sachs, Amazon, Meta | Shrink while sum ≥ target |
| Max Consecutive Ones III | Meta, Amazon | At most k zeros in window |

## How to Talk Through It

1. **Name the clue:** "The problem says *contiguous subarray* and asks for longest/shortest — that's
   a sliding window signal."
2. **State the brute force first:** "Checking every subarray is O(n²); I can avoid recomputation
   because consecutive windows overlap."
3. **Define the window state explicitly:** "My window is `[left, right]`, and I keep a count array
   of characters in it."
4. **Define validity:** "The window is valid when no count exceeds 1." Then say when `left` moves.
5. **Justify complexity:** mention that each pointer only moves forward → O(n) amortized.
6. **Check monotonicity** out loud, especially if negatives are possible — interviewers love this.
7. **Dry-run a tiny example** with a table of `left`, `right`, state, answer before you code.
