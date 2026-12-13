---
title: Heaps & Priority Queues – Interview Questions
type: interview
---

## Conceptual Questions

### Q1. What is a heap? How is it different from a BST?

A heap is a **complete** binary tree with the heap-order property (min-heap: parent ≤ children).
It only guarantees the root is the min/max; siblings are unordered and the array isn't sorted.
A BST orders left < node < right everywhere, supports search and sorted traversal, but needs
balancing; a heap is always balanced (complete) and supports O(1) min/max but O(n) search.

### Q2. How is a heap stored in an array? Give the index formulas.

Level by level. For 0-based index `i`: parent `(i-1)/2`, left `2i+1`, right `2i+2`. Completeness
means there are no gaps, so no pointers are needed — great cache locality.

### Q3. What are the complexities of push, pop, and top?

`top` O(1); `push` O(log n) (sift up along one path); `pop` O(log n) (move last to root, sift down).
Height of a complete tree is ⌊log2 n⌋.

### Q4. Why is building a heap O(n) instead of O(n log n)?

Bottom-up heapify sifts down from the last internal node to the root. Half the nodes are leaves (0
work), a quarter move at most 1 level, an eighth at most 2, ... Σ n/2^(h+1) · h = O(n).

### Q5. How do you find the k-th largest element, and what are the trade-offs?

- Sort: O(n log n).
- **Min-heap of size k**: O(n log k), O(k) space — works for streams.
- **Quickselect**: O(n) average, O(n^2) worst, in-place, not for streams. `std::nth_element` does this.

### Q6. Why use a min-heap (not a max-heap) to keep the k largest elements?

The heap must quickly tell us which of the current k candidates is the *weakest* so we can evict it
when a better one arrives. The weakest of the "k largest" is the smallest → min-heap root.

### Q7. How do you make a min-heap in C++? A heap of custom objects?

`priority_queue<int, vector<int>, greater<int>>`. For custom types, pass a comparator that returns
`true` when `a` has **lower** priority than `b` — for a min-heap by `val`: `a->val > b->val`.

### Q8. How do you find the running median of a stream?

Two heaps: a max-heap for the lower half and a min-heap for the upper half, sizes differ by at most
one. Insert O(log n), median O(1) from the tops.

### Q9. Can you decrease a key or delete an arbitrary element in `std::priority_queue`?

No. Options: **lazy deletion** (push the new value; when an outdated entry reaches the top, skip
it — standard in Dijkstra), a `std::set` (O(log n) erase/update, ordered), or a hand-written indexed
heap that tracks positions.

### Q10. What is heap sort and is it stable?

Build a max-heap (O(n)), then repeatedly swap the root with the last element and sift down
(O(log n) each) → O(n log n) worst case, O(1) extra space. **Not stable** and has poorer cache
behaviour than quicksort in practice.

### Q11. How does a heap help merge k sorted lists?

Keep the current head of each list in a min-heap (size ≤ k). Pop the smallest, append it, push its
successor from the same list. Each of N elements costs O(log k) → O(N log k).

### Q12. Where are priority queues used in real systems?

OS process scheduling, event-driven simulation (next event time), Dijkstra / A* routing, Huffman
coding, load balancers (least-loaded server), timers in networking stacks, top-K analytics.

## Coding Questions Asked Frequently

| Problem | Companies | Key idea |
|---|---|---|
| Kth Largest Element in an Array | Meta, Amazon, Microsoft, Google | Size-k min-heap or quickselect |
| Top K Frequent Elements | Amazon, Meta, Google, Uber | Count + heap / bucket sort |
| Merge k Sorted Lists | Amazon, Meta, Google, Microsoft | Heap of list heads |
| Find Median from Data Stream | Amazon, Google, Meta, Apple | Two balanced heaps |
| K Closest Points to Origin | Meta, Amazon, LinkedIn | Size-k max-heap on distance |
| Task Scheduler | Meta, Amazon, Microsoft | Greedy max-heap / counting formula |
| Reorganize String | Amazon, Google, Meta | Max-heap of counts, hold back last |
| Meeting Rooms II | Google, Meta, Amazon, Bloomberg | Min-heap of end times |
| Sliding Window Median | Google, Amazon | Two heaps with lazy deletion |

## How to Talk Through It

- **Spot the trigger words**: "k largest/smallest/most frequent/closest", "merge k", "median of a
  stream", "always pick the best next", "schedule" → heap.
- **State heap type and size explicitly**: "I'll keep a *min*-heap of size *k*, so the root is the
  k-th largest seen so far."
- **Give complexity in terms of k**: O(n log k) vs O(n log n) — this is usually the point of the question.
- **Mention alternatives**: quickselect (O(n) average) or bucket sort for frequencies; explain why
  the heap is better for streaming input.
- **Be careful with C++ syntax** — write the `priority_queue` declaration slowly and say which
  element is on top. Explain comparator direction out loud.
- For two-heap problems, **state the invariant**: "every element in `lo` ≤ every element in `hi`,
  and `lo.size()` is `hi.size()` or one more."
