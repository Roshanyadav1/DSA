---
title: Merge Two Sorted Lists
slug: merge-two-sorted-lists
difficulty: Easy
order: 3
patterns: [linked-list, dummy-node, two-pointers, merge]
companies: [Amazon, Microsoft, Apple, Meta, Google]
leetcode: https://leetcode.com/problems/merge-two-sorted-lists/
---

## Problem

Given the heads of two **sorted** linked lists `list1` and `list2`, merge them into **one sorted
list** by splicing together their nodes (no new nodes needed). Return the head of the merged list.

## Examples

```text
Input:  list1 = 1 -> 2 -> 4, list2 = 1 -> 3 -> 4
Output: 1 -> 1 -> 2 -> 3 -> 4 -> 4
```

```text
Input:  list1 = (empty), list2 = (empty)
Output: (empty)
```

```text
Input:  list1 = (empty), list2 = 0
Output: 0
```

## Constraints

- Number of nodes in each list is in `[0, 50]`
- `-100 <= Node.val <= 100`
- Both lists are sorted in non-decreasing order.

## Intuition

This is the **merge step of merge sort**, on linked lists. The smallest remaining element overall is
always at the front of one of the two lists. So repeatedly compare the two heads, detach the smaller
one, and append it to the result.

A **dummy node** gives the result list a fixed starting point so we never special-case "the result is
empty, set head". `tail` always points at the last node of the merged list.

```text
dummy -> (tail)
list1:  1 -> 2 -> 4
list2:  1 -> 3 -> 4

compare 1 vs 1 → take list1's 1:   dummy -> 1
compare 2 vs 1 → take list2's 1:   dummy -> 1 -> 1
compare 2 vs 3 → take 2:           dummy -> 1 -> 1 -> 2
...
```

Once one list runs out, the other list's remainder is already sorted → attach it in one step.

## Approach 1: Brute Force

Copy all values from both lists into a vector, sort it, and build a new list.

- Time: **O((n + m) log(n + m))**.
- Space: **O(n + m)** — new vector and new nodes.

## Approach 2: Optimal

Iterative merge with a dummy node:

1. Create `dummy`; `tail = &dummy`.
2. While both `list1` and `list2` are non-null:
   - If `list1->val <= list2->val`: `tail->next = list1`, `list1 = list1->next`.
   - Else: `tail->next = list2`, `list2 = list2->next`.
   - `tail = tail->next`.
3. `tail->next = list1 ? list1 : list2` (attach leftovers).
4. Return `dummy.next`.

**Recursive alternative:** `if (!a) return b; if (!b) return a; if (a->val <= b->val) { a->next =
merge(a->next, b); return a; } else { b->next = merge(a, b->next); return b; }` — elegant, but O(n + m)
stack.

## Dry Run

`list1 = 1→2→4`, `list2 = 1→3→4`

| step | list1 head | list2 head | take | merged so far |
|---|---|---|---|---|
| 1 | 1 | 1 | list1's 1 (`<=` → stable) | 1 |
| 2 | 2 | 1 | list2's 1 | 1→1 |
| 3 | 2 | 3 | 2 | 1→1→2 |
| 4 | 4 | 3 | 3 | 1→1→2→3 |
| 5 | 4 | 4 | list1's 4 | 1→1→2→3→4 |
| 6 | null | 4 | attach rest of list2 | **1→1→2→3→4→4** |

## Complexity

- **Time: O(n + m)** — each node is attached exactly once.
- **Space: O(1)** — only re-linking existing nodes (recursive version: O(n + m) stack).

## Edge Cases

- One or both lists empty → return the other (the loop simply doesn't run).
- Lists of very different lengths → leftover attach handles it in O(1).
- Equal values → `<=` keeps list1's node first (stable).
- Negative values — no special handling.

## Follow-ups & Interview Tips

- *Merge k sorted lists* ([LeetCode 23](https://leetcode.com/problems/merge-k-sorted-lists/)): min-heap
  of heads → O(N log k), or pairwise divide & conquer merging.
- *Sort a linked list* ([Sort List](https://leetcode.com/problems/sort-list/)): merge sort uses this as its merge step.
- Mention the dummy node explicitly — it's the cleanest way and interviewers appreciate it.

## Related Problems

- [Merge k Sorted Lists](https://leetcode.com/problems/merge-k-sorted-lists/)
- [Sort List](https://leetcode.com/problems/sort-list/)
- [Merge Sorted Array](https://leetcode.com/problems/merge-sorted-array/)
- [Reverse Linked List](../01-reverse-linked-list/)
