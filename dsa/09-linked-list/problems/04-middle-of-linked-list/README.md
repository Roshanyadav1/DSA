---
title: Middle of the Linked List
slug: middle-of-linked-list
difficulty: Easy
order: 4
patterns: [linked-list, fast-slow-pointers]
companies: [Amazon, Microsoft, Adobe, Apple]
leetcode: https://leetcode.com/problems/middle-of-the-linked-list/
---

## Problem

Given the `head` of a singly linked list, return the **middle node**. If there are two middle nodes
(even length), return the **second** one.

## Examples

```text
Input:  head = 1 -> 2 -> 3 -> 4 -> 5
Output: node 3   (list from there: 3 -> 4 -> 5)
```

```text
Input:  head = 1 -> 2 -> 3 -> 4 -> 5 -> 6
Output: node 4   (list from there: 4 -> 5 -> 6)
Explanation: middles are 3 and 4; return the second.
```

```text
Input:  head = 1
Output: node 1
```

## Constraints

- Number of nodes in `[1, 100]`
- `1 <= Node.val <= 100`

## Intuition

We don't know the length in advance, and we can't index. Idea: two runners start together; one runs
**twice as fast**. When the fast runner reaches the end, the slow one has covered **half** the
distance — it's at the middle.

```text
odd (5):   S F                         even (6):  S F
           1  2  3  4  5                          1  2  3  4  5  6
              S     F                                S     F
                 S        F(last)                       S        F
                                                           S           F = null
           slow = 3 ✓                                      slow = 4 ✓ (second middle)
```

## Approach 1: Brute Force

Two passes: count the nodes `n`, then walk `n / 2` steps from the head.

- Time: **O(n)** (two passes).
- Space: **O(1)**.

(Or copy nodes into a vector and return `v[n/2]` — O(n) space.)

## Approach 2: Optimal

Fast & slow pointers, one pass:

1. `slow = head`, `fast = head`.
2. While `fast != nullptr && fast->next != nullptr`:
   - `slow = slow->next`; `fast = fast->next->next`.
3. Return `slow`.

**First middle instead?** Use `while (fast->next && fast->next->next)` — useful when you want to split
a list into two halves (merge sort, palindrome check).

## Dry Run

`1 → 2 → 3 → 4 → 5 → 6`

| step | slow | fast | loop condition (fast && fast->next) |
|---|---|---|---|
| 0 | 1 | 1 | true |
| 1 | 2 | 3 | true |
| 2 | 3 | 5 | true |
| 3 | 4 | null | false → stop |

Return node **4**.

## Complexity

- **Time: O(n)** — fast traverses the list once (n/2 iterations).
- **Space: O(1)**.

## Edge Cases

- Single node → loop doesn't run; return head.
- Two nodes → returns the second.
- Make sure the loop condition checks `fast` **before** `fast->next` (short-circuit avoids null deref).

## Follow-ups & Interview Tips

- *Return the first middle?* Change the loop condition (see above) — be explicit which one you return.
- *Delete the middle* ([LeetCode 2095](https://leetcode.com/problems/delete-the-middle-node-of-a-linked-list/)):
  keep a `prev` pointer behind slow.
- This is step 1 of [Palindrome Linked List](https://leetcode.com/problems/palindrome-linked-list/),
  [Reorder List](https://leetcode.com/problems/reorder-list/) and [Sort List](https://leetcode.com/problems/sort-list/).

## Related Problems

- [Linked List Cycle](../02-linked-list-cycle/)
- [Delete the Middle Node of a Linked List](https://leetcode.com/problems/delete-the-middle-node-of-a-linked-list/)
- [Palindrome Linked List](https://leetcode.com/problems/palindrome-linked-list/)
- [Reorder List](https://leetcode.com/problems/reorder-list/)
