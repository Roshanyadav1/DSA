---
title: Reverse Linked List
slug: reverse-linked-list
difficulty: Easy
order: 1
patterns: [linked-list, in-place-reversal, recursion]
companies: [Amazon, Microsoft, Apple, Meta, Google, Adobe]
leetcode: https://leetcode.com/problems/reverse-linked-list/
visualizer: reverse-linked-list
---

## Problem

Given the `head` of a singly linked list, reverse the list and return the **new head**.

## Examples

```text
Input:  head = 1 -> 2 -> 3 -> 4 -> 5
Output: 5 -> 4 -> 3 -> 2 -> 1
```

```text
Input:  head = 1 -> 2
Output: 2 -> 1
```

```text
Input:  head = (empty)
Output: (empty)
```

## Constraints

- Number of nodes in `[0, 5000]`
- `-5000 <= Node.val <= 5000`

## Intuition

Reversing means every arrow must point the other way. We walk the list once and flip each
`next` pointer to point to the **previous** node. The catch: once we flip `cur->next`, we lose the
way forward — so we **save `next` first**.

```text
Before step:   prev      cur      nxt
               null      [1] ---> [2] ---> [3] ---> null

Flip:          null <--- [1]      [2] ---> [3] ---> null
                          ^        ^
Advance:                 prev     cur
```

## Approach 1: Brute Force

Copy values into a vector (or push nodes onto a stack), then write them back in reverse order.

- Time: **O(n)**.
- Space: **O(n)** — extra array/stack.

## Approach 2: Optimal

Iterative three-pointer reversal:

1. `prev = nullptr`, `cur = head`.
2. While `cur != nullptr`:
   1. `nxt = cur->next` (save the rest of the list).
   2. `cur->next = prev` (reverse this link).
   3. `prev = cur` (move prev forward).
   4. `cur = nxt` (move cur forward).
3. Return `prev` (the old tail, now the head).

**Recursive version (also expected in interviews):**

```cpp
ListNode* reverseList(ListNode* head) {
    if (!head || !head->next) return head;      // base: empty or single node
    ListNode* newHead = reverseList(head->next); // reverse the rest
    head->next->next = head;                     // node after head now points back to head
    head->next = nullptr;                        // head becomes the tail
    return newHead;
}
```

## Dry Run

`1 -> 2 -> 3 -> null`

| step | prev | cur | nxt (saved) | after flip | list state (reversed part / rest) |
|---|---|---|---|---|---|
| 0 | null | 1 | – | – | – / 1→2→3 |
| 1 | null | 1 | 2 | 1→null | 1 / 2→3 |
| 2 | 1 | 2 | 3 | 2→1 | 2→1 / 3 |
| 3 | 2 | 3 | null | 3→2 | 3→2→1 / – |
| end | 3 | null | – | – | return **3→2→1** |

## Complexity

- **Time: O(n)** — every node is visited once.
- **Space: O(1)** iterative (O(n) stack for the recursive version).

## Edge Cases

- Empty list → return `nullptr`.
- Single node → returns itself.
- Two nodes → make sure the old head's `next` becomes `nullptr` (otherwise you create a 2-cycle).

## Follow-ups & Interview Tips

- Be ready to write **both** iterative and recursive versions and compare space.
- *Reverse a sub-range* [left, right]: [Reverse Linked List II](https://leetcode.com/problems/reverse-linked-list-ii/).
- *Reverse in groups of k*: [Reverse Nodes in k-Group](https://leetcode.com/problems/reverse-nodes-in-k-group/).
- This is a building block for palindrome check and reorder list.
- Narrate the four assignments in order: save, flip, advance prev, advance cur.

## Related Problems

- [Reverse Linked List II](https://leetcode.com/problems/reverse-linked-list-ii/)
- [Palindrome Linked List](https://leetcode.com/problems/palindrome-linked-list/)
- [Reorder List](https://leetcode.com/problems/reorder-list/)
- [Reverse Nodes in k-Group](https://leetcode.com/problems/reverse-nodes-in-k-group/)
- [Middle of the Linked List](../04-middle-of-linked-list/)
