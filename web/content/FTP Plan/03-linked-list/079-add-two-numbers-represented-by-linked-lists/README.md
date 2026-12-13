---
title: "Add two numbers represented by linked lists"
number: 79
slug: 079-add-two-numbers-represented-by-linked-lists
level: Intermediate
difficulty: Medium
patterns: [dummy-node, carry-simulation, linked-list]
link: https://leetcode.com/problems/add-two-numbers/
---

## Problem

Two non-negative integers are stored as linked lists of digits in **reverse order** (the ones digit is the head). Return their sum as a linked list in the same format. Numbers have no leading zeros, except the number 0 itself.

- **Input:** `l1`, `l2`
- **Output:** head of the sum list

## Example

```text
Input:  2 -> 4 -> 3   (342)
        5 -> 6 -> 4   (465)
Output: 7 -> 0 -> 8   (807)

Input:  9 -> 9 -> 9   (999)
        1             (1)
Output: 0 -> 0 -> 0 -> 1   (1000)
```

## Approach

**Intuition:** this is primary-school column addition. Reverse order is a gift: the heads are the ones digits, which is exactly where addition starts. Add digit by digit, keep a `carry`, and append one new node per column.

Brute force: convert each list to an integer, add, convert back. Breaks on overflow (lists can have 100+ digits), so it is not acceptable.

Optimal:
1. `dummy`, `tail = &dummy`, `carry = 0`.
2. While `l1 || l2 || carry`:
   - `sum = carry + (l1 ? l1->val : 0) + (l2 ? l2->val : 0)`, advance the lists that exist.
   - `carry = sum / 10`; append `new ListNode(sum % 10)`.
3. Return `dummy.next`.

## Dry Run

`999 + 1`:

| Column | d1 | d2 | carry in | sum | digit | carry out |
|--------|----|----|----------|-----|-------|-----------|
| 1 | 9 | 1 | 0 | 10 | 0 | 1 |
| 2 | 9 | - | 1 | 10 | 0 | 1 |
| 3 | 9 | - | 1 | 10 | 0 | 1 |
| 4 | - | - | 1 | 1 | 1 | 0 |

Result: `0 -> 0 -> 0 -> 1`.

## Complexity

- **Time:** O(max(m, n)), one iteration per column.
- **Space:** O(max(m, n)) for the output list; O(1) extra.

## Edge Cases

- Different lengths: treat a missing digit as 0.
- Final carry: `999 + 1` needs an extra node; that is why `carry` is in the loop condition.
- One number is 0 (`0` list).

## Tips & Tricks

- Recognize: "digits stored in reverse order" -> simulate addition directly.
- Put `carry` in the `while` condition; forgetting the final carry is the #1 bug.
- Dummy node avoids special-casing the first digit.
- Never convert to `int`/`long long`; inputs are designed to overflow.

## Interview Follow-ups

- Digits in **forward** order (LeetCode 445): reverse both lists first, or push digits onto two stacks.
- Do it without modifying the inputs and without reversing (stacks or recursion with length padding).
- Subtract or multiply two numbers stored as lists.
- Add 1 to a number stored as a list in forward order (GFG classic).
