---
title: Linked List – Practice Set
type: practice
---

## Easy

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Reverse Linked List | In-place reversal | https://leetcode.com/problems/reverse-linked-list/ | prev / cur / next. |
| 2 | Merge Two Sorted Lists | Dummy node | https://leetcode.com/problems/merge-two-sorted-lists/ | Attach the smaller head each step. |
| 3 | Linked List Cycle | Fast & slow | https://leetcode.com/problems/linked-list-cycle/ | They meet iff there's a cycle. |
| 4 | Middle of the Linked List | Fast & slow | https://leetcode.com/problems/middle-of-the-linked-list/ | Loop while `fast && fast->next`. |
| 5 | Remove Linked List Elements | Dummy node | https://leetcode.com/problems/remove-linked-list-elements/ | Skip matching `cur->next`. |
| 6 | Palindrome Linked List | Middle + reverse | https://leetcode.com/problems/palindrome-linked-list/ | Reverse second half, compare. |
| 7 | Intersection of Two Linked Lists | Two pointers switch heads | https://leetcode.com/problems/intersection-of-two-linked-lists/ | Both travel a+b+c. |

## Medium

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Remove Nth Node From End of List | Gap pointers + dummy | https://leetcode.com/problems/remove-nth-node-from-end-of-list/ | Fast goes n+1 ahead of slow. |
| 2 | Linked List Cycle II | Floyd + reset | https://leetcode.com/problems/linked-list-cycle-ii/ | After meeting, move one pointer to head. |
| 3 | Add Two Numbers | Digit-by-digit with carry | https://leetcode.com/problems/add-two-numbers/ | Dummy node; loop while carry too. |
| 4 | Reorder List | Middle + reverse + merge | https://leetcode.com/problems/reorder-list/ | Three standard steps. |
| 5 | Odd Even Linked List | Two sub-lists | https://leetcode.com/problems/odd-even-linked-list/ | Keep odd & even tails, join. |
| 6 | Reverse Linked List II | Sub-range reversal | https://leetcode.com/problems/reverse-linked-list-ii/ | Head-insertion inside the range. |
| 7 | Sort List | Merge sort | https://leetcode.com/problems/sort-list/ | Split at middle, merge. |
| 8 | Copy List with Random Pointer | Hash map / interleave | https://leetcode.com/problems/copy-list-with-random-pointer/ | Map old→new, or weave copies in. |
| 9 | LRU Cache | Hash map + doubly linked list | https://leetcode.com/problems/lru-cache/ | Move to front on access. |

## Hard

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Reverse Nodes in k-Group | Repeated sub-reversal | https://leetcode.com/problems/reverse-nodes-in-k-group/ | Check k nodes exist before reversing. |
| 2 | Merge k Sorted Lists | Min-heap / divide & conquer | https://leetcode.com/problems/merge-k-sorted-lists/ | Heap of current heads. |
| 3 | LFU Cache | Frequency buckets of lists | https://leetcode.com/problems/lfu-cache/ | Map freq → list; track minFreq. |
| 4 | Flattening a Linked List (GFG) | Merge on bottom pointers | https://www.geeksforgeeks.org/problems/flattening-a-linked-list/1 | Merge lists pairwise from the right. |
| 5 | Design Skiplist | Multi-level linked lists | https://leetcode.com/problems/design-skiplist/ | Random level per node. |

## Revision Plan

| Day | What to do |
|---|---|
| Day 1 | Easy 1–4. Write reversal and fast/slow templates from memory; draw pointer diagrams for each step. |
| Day 3 | Re-solve Easy 1 recursively. Easy 5–7, Medium 1–2. |
| Day 7 | Medium 3–7 (they combine middle + reverse + merge). |
| Day 21 | Medium 8–9 and Hard 1–2 under a timer; re-do LRU Cache from scratch. |
