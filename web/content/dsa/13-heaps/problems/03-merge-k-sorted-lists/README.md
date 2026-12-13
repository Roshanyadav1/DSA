---
title: Merge k Sorted Lists
slug: merge-k-sorted-lists
difficulty: Hard
order: 3
patterns: [heap, linked-list, k-way-merge, divide-and-conquer]
companies: [Amazon, Meta, Google, Microsoft, Uber]
leetcode: https://leetcode.com/problems/merge-k-sorted-lists/
---

## Problem

You are given an array of `k` linked lists, each sorted in ascending order. Merge them all into
**one sorted linked list** and return its head.

## Examples

```text
Input:  lists = [[1,4,5],[1,3,4],[2,6]]
Output: [1,1,2,3,4,4,5,6]
Explanation:
  1 -> 4 -> 5
  1 -> 3 -> 4
  2 -> 6
  merged: 1 -> 1 -> 2 -> 3 -> 4 -> 4 -> 5 -> 6
```

```text
Input:  lists = []
Output: []
```

```text
Input:  lists = [[]]
Output: []
```

## Constraints

- `k == lists.length`, `0 <= k <= 10^4`
- `0 <= lists[i].length <= 500`
- `-10^4 <= lists[i][j] <= 10^4`, each list sorted ascending
- Total nodes `N <= 10^4`

## Intuition

Merging **two** sorted lists: repeatedly compare the two heads and take the smaller. With **k**
lists, at every step the next output node is the **smallest of the k current heads**. Scanning k
heads each time costs O(k) per node → O(N·k).

A **min-heap of the current heads** gives the smallest head in O(log k). After taking a node, push
its `next` (the new head of that list) into the heap.

```text
heads in heap: {1(a), 1(b), 2(c)}
pop 1(a) -> output 1, push 4(a)       heap {1(b), 2(c), 4(a)}
pop 1(b) -> output 1, push 3(b)       heap {2(c), 3(b), 4(a)}
pop 2(c) -> output 2, push 6(c)       heap {3(b), 4(a), 6(c)}
...
```

This is the **k-way merge** pattern — the same idea external sorting uses to merge sorted files
that don't fit in memory.

## Approach 1: Brute Force

Collect all node values into an array, sort, and build a new list.

- **Time O(N log N)**, **Space O(N)**.

(Another naive approach: merge lists one by one into a growing result — O(N·k) time.)

## Approach 2: Optimal

Min-heap of list nodes:

1. Push the head of every non-empty list into a min-heap ordered by `val`.
2. Create a `dummy` node; `tail = &dummy`.
3. While the heap is non-empty:
   1. Pop the smallest node `n`; set `tail->next = n`, `tail = n`.
   2. If `n->next` exists, push it.
4. Return `dummy.next`.

Alternative with the same complexity and O(1) extra space: **divide and conquer** — merge lists in
pairs (0+1, 2+3, ...), then pairs of results, like merge sort. log k rounds × O(N) each.

## Dry Run

Example 1 (a = 1→4→5, b = 1→3→4, c = 2→6):

| step | popped | output so far | pushed | heap after |
|---|---|---|---|---|
| 0 | — | — | a1, b1, c2 | {1a, 1b, 2c} |
| 1 | 1a | 1 | 4a | {1b, 2c, 4a} |
| 2 | 1b | 1 1 | 3b | {2c, 3b, 4a} |
| 3 | 2c | 1 1 2 | 6c | {3b, 4a, 6c} |
| 4 | 3b | 1 1 2 3 | 4b | {4a, 4b, 6c} |
| 5 | 4a | 1 1 2 3 4 | 5a | {4b, 5a, 6c} |
| 6 | 4b | 1 1 2 3 4 4 | — | {5a, 6c} |
| 7 | 5a | ... 5 | — | {6c} |
| 8 | 6c | 1 1 2 3 4 4 5 6 | — | {} |

## Complexity

- **Time: O(N log k)** — each of the N nodes is pushed and popped once on a heap of size ≤ k.
- **Space: O(k)** for the heap (nodes are relinked in place, no new nodes created).

## Edge Cases

- `lists` is empty → return `nullptr`.
- Some (or all) lists are empty (`[[]]`) → skip null heads when seeding the heap.
- k = 1 → return that list.
- Duplicate values across lists — order among equals doesn't matter.

## Follow-ups & Interview Tips

- The comparator for a min-heap of pointers: `[](ListNode* a, ListNode* b){ return a->val > b->val; }`
  — explain why it's `>`.
- Compare the heap approach with **divide & conquer** (same O(N log k), O(1) extra space, no heap).
- Mention the naive sequential merge is O(N·k) — show you know why it's worse.
- Real-world: merging sorted log files / SSTables (LSM trees), external merge sort.

## Related Problems

- [Merge Two Sorted Lists](https://leetcode.com/problems/merge-two-sorted-lists/)
- [Kth Smallest Element in a Sorted Matrix](https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/)
- [Smallest Range Covering Elements from K Lists](https://leetcode.com/problems/smallest-range-covering-elements-from-k-lists/)
- [Find K Pairs with Smallest Sums](https://leetcode.com/problems/find-k-pairs-with-smallest-sums/)
- [GFG – Merge K sorted linked lists](https://www.geeksforgeeks.org/problems/merge-k-sorted-linked-lists/1)
