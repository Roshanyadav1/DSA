---
title: Remove Nth Node From End of List
slug: remove-nth-node-from-end
difficulty: Medium
order: 5
patterns: [linked-list, two-pointers, dummy-node]
companies: [Meta, Amazon, Google, Microsoft, Bloomberg]
leetcode: https://leetcode.com/problems/remove-nth-node-from-end-of-list/
---

## Problem

Given the `head` of a linked list, remove the **n-th node from the end** and return the head.
Follow-up: do it in **one pass**.

## Examples

```text
Input:  head = 1 -> 2 -> 3 -> 4 -> 5, n = 2
Output: 1 -> 2 -> 3 -> 5
Explanation: the 2nd node from the end is 4.
```

```text
Input:  head = 1, n = 1
Output: (empty)
```

```text
Input:  head = 1 -> 2, n = 2
Output: 2
Explanation: removing the head itself.
```

## Constraints

- Number of nodes `sz` in `[1, 30]`
- `0 <= Node.val <= 100`
- `1 <= n <= sz`

## Intuition

To delete a node in a singly linked list we need its **predecessor** (`prev->next = prev->next->next`).
"n-th from the end" is "(sz − n + 1)-th from the start" — but we don't know `sz` without an extra pass.

**Gap trick:** if two pointers are exactly `n + 1` nodes apart and the front one reaches `nullptr`,
the back one is exactly at the predecessor of the node to delete.

A **dummy** node before the head handles the case where the head itself is removed (n = sz).

```text
n = 2
dummy -> 1 -> 2 -> 3 -> 4 -> 5 -> null
slow                              
fast moves n+1 = 3 steps:  fast at 3

move both until fast == null:
dummy -> 1 -> 2 -> 3 -> 4 -> 5 -> null
                   slow             fast
slow->next (4) is the target → slow->next = slow->next->next
```

## Approach 1: Brute Force

Two passes: count `sz`, then walk `sz − n` steps from a dummy node to the predecessor and unlink.

- Time: **O(sz)** (two passes).
- Space: **O(1)**.

Perfectly acceptable — but the follow-up asks for one pass.

## Approach 2: Optimal

One pass with a dummy node and a gap of `n + 1`:

1. `dummy.next = head`; `fast = slow = &dummy`.
2. Move `fast` forward `n + 1` times.
3. While `fast != nullptr`: move both `fast` and `slow` one step.
4. Now `slow->next` is the node to delete: `target = slow->next; slow->next = target->next; delete target;`.
5. Return `dummy.next`.

## Dry Run

`1→2→3→4→5`, `n = 2` (D = dummy)

| phase | fast | slow | note |
|---|---|---|---|
| start | D | D | |
| advance 1 | 1 | D | |
| advance 2 | 2 | D | |
| advance 3 | 3 | D | gap = n + 1 = 3 |
| move both | 4 | 1 | |
| move both | 5 | 2 | |
| move both | null | 3 | stop |
| unlink | – | 3 | 3->next = 5 → **1→2→3→5** |

## Complexity

- **Time: O(sz)** — one traversal.
- **Space: O(1)**.

## Edge Cases

- Removing the head (`n == sz`) → slow stays at dummy; `dummy.next` changes. That's why we return
  `dummy.next`, not `head`.
- Single node, n = 1 → empty list.
- Removing the tail (n = 1).
- n is guaranteed valid here; in an interview, ask what to do if n > length.

## Follow-ups & Interview Tips

- Explain why the gap is `n + 1` (we want the **predecessor**, not the node).
- In C++ mention `delete`-ing the removed node to avoid leaks.
- Same gap idea: [Rotate List](https://leetcode.com/problems/rotate-list/),
  [Swapping Nodes in a Linked List](https://leetcode.com/problems/swapping-nodes-in-a-linked-list/),
  "k-th node from end" on GFG.

## Related Problems

- [Middle of the Linked List](../04-middle-of-linked-list/)
- [Rotate List](https://leetcode.com/problems/rotate-list/)
- [Swapping Nodes in a Linked List](https://leetcode.com/problems/swapping-nodes-in-a-linked-list/)
- [Nth node from end of linked list (GFG)](https://www.geeksforgeeks.org/problems/nth-node-from-end-of-linked-list/1)
