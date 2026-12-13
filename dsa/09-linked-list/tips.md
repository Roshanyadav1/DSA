---
title: Linked List – Tips & Tricks
type: tips
---

## Tips & Tricks

1. **Dummy head node.** `ListNode dummy(0); dummy.next = head;` removes the special cases for deleting or inserting the head.
2. **Fast & slow pointers.** Use them to find the middle, detect a cycle, or find the cycle start (reset one pointer to head and move both 1 step).
3. **Nth from end.** Move `fast` n steps ahead first, then move both pointers together.
4. **Reverse in 3 lines.** `nxt = cur->next; cur->next = prev; prev = cur; cur = nxt;`. Draw the boxes!
5. **Null checks.** Before `p->next->next`, check both `p` and `p->next`.
6. **Merge pattern.** Keep a `tail` pointer starting at the dummy, always attach the smaller node, and attach the leftover list at the end.
7. **Draw it.** Sketch 3–4 nodes with arrows on paper. Most linked-list bugs show up immediately on a drawing.

> 💡 See also: [General problem-solving tips](../../guides/TIPS_AND_TRICKS.md)
