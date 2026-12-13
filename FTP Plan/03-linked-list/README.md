---
title: Linked List
slug: linked-list
order: 3
summary: Pointer manipulation on singly and doubly linked lists, from basic traversal to k-group reversal, deep copies and an O(1) LRU cache.
---

## Overview

Linked-list problems are rarely about clever math. They test whether you can move pointers in the right order without losing part of the list. This section trains a handful of reusable moves:

- **Traversal and counting:** walk until `nullptr` (length, rotate, add two numbers).
- **Dummy node:** a fake head so inserting/removing at the head is not a special case (merge, remove n-th, k-group).
- **Fast and slow pointers:** middle, cycle detection, loop start, palindrome split.
- **Fixed-gap two pointers:** n-th node from the end, intersection of two lists.
- **In-place reversal:** reverse whole list, second half, or k-sized groups.
- **Merging sorted lists:** two lists, k lists (heap), flatten, merge sort.
- **List + hash map:** deep copy with random pointers, LRU cache.

## Problems

| # | Problem | Level | Difficulty | Pattern | Animated |
|---|---------|-------|------------|---------|----------|
| 71 | [Reverse a linked list](./071-reverse-a-linked-list/) | Basic | Easy | in-place-reversal | ▶ |
| 72 | [Detect cycle in linked list](./072-detect-cycle-in-linked-list/) | Basic | Easy | fast-slow-pointers | ▶ |
| 73 | [Find middle of linked list](./073-find-middle-of-linked-list/) | Basic | Easy | fast-slow-pointers | |
| 74 | [Merge two sorted linked lists](./074-merge-two-sorted-linked-lists/) | Basic | Easy | dummy-node | |
| 75 | [Remove duplicates from sorted linked list](./075-remove-duplicates-from-sorted-linked-list/) | Basic | Easy | in-place | |
| 76 | [Delete node without head pointer](./076-delete-node-without-head-pointer/) | Basic | Medium | value-copy | |
| 77 | [Find length of linked list](./077-find-length-of-linked-list/) | Basic | Easy | traversal | |
| 78 | [Intersection point of two linked lists](./078-intersection-point-of-two-linked-lists/) | Intermediate | Easy | two-pointers | |
| 79 | [Add two numbers represented by linked lists](./079-add-two-numbers-represented-by-linked-lists/) | Intermediate | Medium | carry-simulation | |
| 80 | [Flatten a linked list](./080-flatten-a-linked-list/) | Intermediate | Medium | merge-sorted-lists | |
| 81 | [Rotate linked list](./081-rotate-linked-list/) | Intermediate | Medium | ring-and-cut | |
| 82 | [Check palindrome linked list](./082-check-palindrome-linked-list/) | Intermediate | Easy | fast-slow-pointers | |
| 83 | [Remove N-th node from end](./083-remove-n-th-node-from-end/) | Intermediate | Medium | two-pointers | |
| 84 | [Odd-Even linked list](./084-odd-even-linked-list/) | Intermediate | Medium | list-partition | |
| 85 | [Clone linked list with random pointers](./085-clone-linked-list-with-random-pointers/) | Advanced | Medium | hashmap | |
| 86 | [Merge K sorted linked lists](./086-merge-k-sorted-linked-lists/) | Advanced | Hard | heap | |
| 87 | [Sort a linked list (Merge Sort)](./087-sort-a-linked-list/) | Advanced | Medium | merge-sort | |
| 88 | [Reverse nodes in k-group](./088-reverse-nodes-in-k-group/) | Advanced | Hard | in-place-reversal | |
| 89 | [Detect and remove loop](./089-detect-and-remove-loop/) | Advanced | Medium | fast-slow-pointers | ▶ |
| 90 | [LRU Cache (linked list + hashmap)](./090-lru-cache/) | Advanced | Medium | design | |

## Study Order & Tips

Suggested order (each group reuses the previous one):

1. **Basics:** 77 length -> 71 reverse -> 73 middle -> 74 merge two -> 75 remove duplicates -> 76 delete without head.
2. **Two pointers:** 72 detect cycle -> 89 detect and remove loop -> 83 remove n-th from end -> 78 intersection.
3. **Re-linking:** 81 rotate -> 84 odd-even -> 79 add two numbers -> 82 palindrome (middle + reverse).
4. **Composition:** 87 merge sort (middle + merge) -> 80 flatten -> 86 merge K -> 88 k-group reversal.
5. **List + map:** 85 clone with random pointers -> 90 LRU cache.

Tips:

- **Draw it.** Three boxes and arrows on paper catch most pointer-order bugs before you code.
- **Save before you overwrite:** `nxt = cur->next` always comes before `cur->next = ...`.
- **Use a dummy node** whenever the head can change; return `dummy.next`.
- **Know both middle loops:** `fast && fast->next` (second middle) vs `fast->next && fast->next->next` (first middle).
- **Check null before `->next->next`**; most crashes are a missing `fast->next` check.
- **Compare nodes by address**, not by value, in intersection and cycle problems.
- **Free memory** you unlink in C++ (`delete`), and break cycles before freeing a list.
- Test every solution on: empty list, one node, two nodes, and odd vs even length.
