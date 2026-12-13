---
title: Heaps – Tips & Tricks
type: tips
---

## Tips & Tricks

1. **Top K largest → min-heap of size K.** Push each element and pop when the size exceeds K. The top is the K-th largest. Cost: O(n log k).
2. **Default is max-heap.** `priority_queue<int>` is a max-heap. A min-heap needs `greater<int>` (or push negated values).
3. **Pairs order by first.** `pq.push({dist, node})` orders by `dist`, which is exactly what Dijkstra needs.
4. **K-way merge.** Push the head of each list into a min-heap. Pop the smallest and push its next node.
5. **Median of a stream.** Use a max-heap for the lower half and a min-heap for the upper half. Rebalance so their sizes differ by at most 1.
6. **Heapify is O(n).** Building a heap from n elements at once is O(n), not O(n log n).
7. **Alternative.** `nth_element` (quickselect) finds the K-th element in O(n) average when you don't need a stream.

> 💡 See also: [General problem-solving tips](../../guides/TIPS_AND_TRICKS.md)
