---
title: "Check palindrome linked list"
number: 82
slug: 082-check-palindrome-linked-list
level: Intermediate
difficulty: Easy
patterns: [fast-slow-pointers, in-place-reversal]
link: https://leetcode.com/problems/palindrome-linked-list/
---

## Problem

Given the `head` of a singly linked list, return `true` if its values read the same forwards and backwards. Aim for O(n) time and O(1) extra space.

- **Input:** `head`
- **Output:** boolean

## Example

```text
Input:  1 -> 2 -> 2 -> 1
Output: true

Input:  1 -> 2
Output: false
```

## Approach

**Intuition:** a palindrome check compares the first half with the *reversed* second half. We cannot walk backwards in a singly linked list, so we **reverse the second half in place**, compare, and then reverse it back so the caller's list is untouched.

Brute force: copy values to a vector and use two pointers from both ends. O(n) time, O(n) space. (A stack works the same way.)

Optimal (O(1) space):
1. Find the end of the first half with slow/fast, using `while (fast->next && fast->next->next)` so `slow` stops at the first middle.
2. `second = reverse(slow->next)`.
3. Walk `p = head` and `q = second` together while `q` exists; any mismatch -> `false`.
4. Restore: `slow->next = reverse(second)`.

## Dry Run

`1 -> 2 -> 3 -> 2 -> 1`:

| Step | state |
|------|-------|
| find middle | slow = 3 (fast stops at last 1) |
| reverse 2nd half | `2 -> 1` becomes `1 -> 2` |
| compare | 1==1, 2==2, q ends -> true |
| restore | list is `1 2 3 2 1` again |

For odd length, the middle node stays in the first half and is never compared, which is correct.

## Complexity

- **Time:** O(n): middle O(n/2), reverse O(n/2), compare O(n/2), restore O(n/2).
- **Space:** O(1), in-place reversal.

## Edge Cases

- Empty list or single node: `true`.
- Two nodes: equal values -> `true`, otherwise `false`.
- Odd vs even length (the middle node of an odd list needs no partner).

## Tips & Tricks

- This problem = **#73 (middle) + #71 (reverse) + compare**. Learn it as a combo.
- Loop only while the **second** half has nodes; it is never longer than the first.
- Restoring the list is polite and often asked for ("don't modify the input").
- Recursive trick: a global front pointer compared on the way back up the recursion, O(n) stack space.

## Interview Follow-ups

- Do it without modifying the list (vector/stack, O(n) space).
- Is a **doubly** linked list a palindrome? (Two pointers from both ends.)
- Reorder list `L0 Ln L1 Ln-1 ...` (LeetCode 143) uses the same split + reverse + weave steps.
