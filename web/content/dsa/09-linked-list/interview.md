---
title: Linked List – Interview Questions
type: interview
---

## Conceptual Questions

### Q1. When would you choose a linked list over an array?
When you need frequent O(1) insertions/deletions at known positions (given a node pointer) and don't
need random access — e.g., LRU caches, queues, splicing sequences. Arrays win for indexing, cache
locality, and memory overhead.

### Q2. What is the time complexity of accessing, inserting, and deleting?
Access/search: O(n). Insert/delete at head: O(1). Insert/delete after a known node: O(1).
Delete a known node in a singly list: O(n) to find its predecessor (O(1) in a doubly list).

### Q3. What is a dummy (sentinel) node and why use it?
A fake node placed before the real head. It makes operations on the head identical to operations on
any other node, removing special cases; at the end return `dummy.next`.

### Q4. How does Floyd's cycle detection work?
Slow moves 1 step, fast moves 2. If there's no cycle, fast reaches `nullptr`. If there is one, once
both are inside the cycle the gap between them shrinks by 1 each step, so they must meet. O(n) time,
O(1) space.

### Q5. How do you find the start of a cycle?
After slow and fast meet, move one pointer back to head and advance both by 1 step; they meet at the
cycle start. Reason: if `a` = distance head→start and `b` = start→meeting point, then
`a ≡ (cycle length − b) (mod cycle length)`.

### Q6. How do you reverse a linked list, and what's the complexity?
Iteratively with `prev`, `cur`, `next`: save `next`, point `cur->next` to `prev`, advance both. O(n)
time, O(1) space. Recursively: reverse the rest, then `head->next->next = head; head->next = nullptr` —
O(n) stack space.

### Q7. How do you find the k-th node from the end in one pass?
Move a `fast` pointer k steps ahead, then move `fast` and `slow` together until `fast` is null;
`slow` is the answer.

### Q8. Singly vs doubly linked list?
Doubly linked nodes also store `prev`, allowing backward traversal and O(1) deletion of a given node,
at the cost of extra memory and more pointers to update. `std::list` is doubly linked;
`std::forward_list` is singly linked.

### Q9. How do you delete a node when you only have a pointer to it (not the head)?
Copy the next node's value into it and delete the next node (`node->val = node->next->val;
node->next = node->next->next;`). Doesn't work for the tail.

### Q10. Why is merge sort preferred for sorting linked lists?
It needs only sequential access, merging is O(1) extra space by relinking, and splitting uses
fast/slow pointers. Quick sort and heap sort rely on random access.

### Q11. How do you check if a linked list is a palindrome in O(1) space?
Find the middle (fast/slow), reverse the second half, compare the two halves, then (optionally)
reverse it back to restore the list.

## Coding Questions Asked Frequently

| Problem | Companies | Key idea |
|---|---|---|
| Reverse Linked List | Amazon, Microsoft, Apple, Meta | prev/cur/next |
| Merge Two Sorted Lists | Amazon, Microsoft, Apple | Dummy + tail pointer |
| Linked List Cycle (I & II) | Amazon, Microsoft, Goldman Sachs | Floyd's algorithm |
| Remove Nth Node From End | Meta, Amazon, Google | Dummy + gap of n |
| LRU Cache | Amazon, Meta, Google, Microsoft | Hash map + doubly linked list |
| Merge k Sorted Lists | Amazon, Meta, Google | Min-heap of heads |
| Add Two Numbers | Amazon, Microsoft, Bloomberg | Carry, dummy node |
| Reverse Nodes in k-Group | Microsoft, Amazon | Reverse blocks, reconnect |

## How to Talk Through It

1. **Draw boxes and arrows** before coding; walk through pointer changes on a 3–4 node example.
2. **Say which technique** you'll use: dummy node, reversal, fast/slow, or gap pointers.
3. **Name every pointer** (`prev`, `cur`, `nxt`, `tail`) and state what it means at each loop iteration.
4. **Order of assignments:** say "I save `next` first so I don't lose the rest of the list."
5. **Check edge cases out loud:** empty list, one node, two nodes, operation on the head, on the tail.
6. **Mention space:** iterative O(1) vs recursive O(n) stack.
