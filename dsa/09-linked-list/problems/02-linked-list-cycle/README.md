---
title: Linked List Cycle
slug: linked-list-cycle
difficulty: Easy
order: 2
patterns: [linked-list, fast-slow-pointers, floyd-cycle-detection]
companies: [Amazon, Microsoft, Goldman Sachs, Bloomberg, Yahoo]
leetcode: https://leetcode.com/problems/linked-list-cycle/
visualizer: fast-slow-pointers
---

## Problem

Given `head`, determine whether the linked list contains a **cycle** — i.e., some node can be
reached again by continuously following `next`. Return `true` if there is a cycle, otherwise `false`.
(LeetCode describes the cycle with `pos`, the index the tail connects to; `pos = -1` means no cycle.
`pos` is not passed to your function.)

## Examples

```text
Input:  head = [3,2,0,-4], pos = 1
Output: true
Explanation: the tail (-4) connects back to the node at index 1 (value 2).

   3 -> 2 -> 0 -> -4
        ^          |
        +----------+
```

```text
Input:  head = [1,2], pos = 0
Output: true
Explanation: 2 points back to 1.
```

```text
Input:  head = [1], pos = -1
Output: false
```

## Constraints

- Number of nodes in `[0, 10^4]`
- `-10^5 <= Node.val <= 10^5`
- `pos` is `-1` or a valid index.
- Follow-up: can you solve it with **O(1)** memory?

## Intuition

If there's no cycle, walking the list eventually hits `nullptr`. If there is a cycle, we walk forever
— so we need a way to *notice* we're going around in circles.

**Tortoise and hare:** two runners on a circular track, one twice as fast. The fast one will
eventually **lap** the slow one. In list terms: `slow` moves 1 node per step, `fast` moves 2. Once
both are inside the cycle, the distance from fast to slow (going forward) decreases by exactly
**1 per step**, so it must hit 0 — they meet. If there's no cycle, `fast` falls off the end.

```text
step 0:  S,F at 3
step 1:  S=2, F=0
step 2:  S=0, F=2        (F went 0 → -4 → 2)
step 3:  S=-4, F=-4      ← meet → cycle!
```

## Approach 1: Brute Force

Walk the list, storing every visited node **address** in an `unordered_set`. If you see an address
twice → cycle. If you hit `nullptr` → no cycle.

- Time: **O(n)**.
- Space: **O(n)** for the set.

## Approach 2: Optimal

Floyd's cycle detection:

1. `slow = head`, `fast = head`.
2. While `fast != nullptr && fast->next != nullptr`:
   1. `slow = slow->next`.
   2. `fast = fast->next->next`.
   3. If `slow == fast` → return `true`.
3. Return `false` (fast reached the end).

## Dry Run

`[3,2,0,-4]`, tail → index 1

| step | slow | fast | equal? |
|---|---|---|---|
| 0 | 3 | 3 | (start) |
| 1 | 2 | 0 | no |
| 2 | 0 | 2 | no |
| 3 | -4 | -4 | **yes → true** |

`[1]` (no cycle): `fast->next == nullptr` → loop never runs → **false**.

## Complexity

- **Time: O(n)** — slow enters the cycle within n steps; after that they meet within one cycle length (≤ n).
- **Space: O(1)** — two pointers.

## Edge Cases

- Empty list → false.
- Single node with no cycle → false; single node pointing to itself → true.
- Cycle that includes the head (`pos = 0`).
- Compare **node pointers**, never values — values may repeat.

## Follow-ups & Interview Tips

- *Where does the cycle start?* ([Linked List Cycle II](https://leetcode.com/problems/linked-list-cycle-ii/))
  After meeting, reset one pointer to `head`; move both 1 step at a time; they meet at the cycle start.
- *Cycle length?* From the meeting point, walk until you return, counting steps.
- Same idea detects cycles in **functional graphs**: [Happy Number](https://leetcode.com/problems/happy-number/),
  [Find the Duplicate Number](https://leetcode.com/problems/find-the-duplicate-number/).
- Explain *why* they must meet (gap decreases by 1 each step) — that's what interviewers want to hear.

## Related Problems

- [Linked List Cycle II](https://leetcode.com/problems/linked-list-cycle-ii/)
- [Happy Number](https://leetcode.com/problems/happy-number/)
- [Find the Duplicate Number](https://leetcode.com/problems/find-the-duplicate-number/)
- [Middle of the Linked List](../04-middle-of-linked-list/)
