---
title: "Find duplicate number (fast-slow pointer)"
number: 21
slug: 021-find-duplicate-number
level: Intermediate
difficulty: Medium
patterns: [fast-slow-pointers, cycle-detection]
link: https://leetcode.com/problems/find-the-duplicate-number/
---

## Problem

You get an array `nums` of `n + 1` integers where every value is in the range `[1, n]`. By the
pigeonhole principle at least one value repeats. Exactly one value is duplicated, though it may
appear more than twice. Return that value **without modifying the array** and using **O(1)** extra
space.

- Input: `vector<int> nums` (size `n + 1`, values in `1..n`)
- Output: the duplicated value

## Example

```text
Input:  nums = [1, 3, 4, 2, 2]
Output: 2

Input:  nums = [3, 1, 3, 4, 2]
Output: 3
```

## Approach

**Intuition.** Treat the array as a linked list: from index `i` you "jump" to index `nums[i]`.
Because every value is in `1..n`, you never leave the array, and index `0` is never a target, so
it is a safe start. Two indices point to the same next node (the duplicate value), so the walk
must enter a **cycle**, and the **entrance of that cycle is the duplicate**. This is exactly
Floyd's cycle detection from linked lists (Linked List Cycle II).

Brute force: sort a copy or use a hash set, O(n log n) or O(n) extra space. Both break the rules.

1. `slow = nums[0]`, `fast = nums[nums[0]]`.
2. Move `slow` one step and `fast` two steps until they meet (inside the cycle).
3. Reset `slow = 0`. Move both one step at a time.
4. The index where they meet again is the cycle entrance, which is the duplicate.

Why step 3 works: if the distance from the start to the entrance is `a` and the meeting point is
`b` steps into a cycle of length `c`, then `2(a + b) = a + b + kc`, so `a = kc − b`. Walking `a`
steps from the meeting point lands exactly on the entrance.

## Dry Run

`nums = [1, 3, 4, 2, 2]` (index → value: 0→1, 1→3, 2→4, 3→2, 4→2)

| Phase | slow | fast | note |
|-------|------|------|------|
| init  | 1    | 3    | slow = nums[0], fast = nums[nums[0]] |
| 1     | 3    | 4    | fast: 3→2→4 |
| 1     | 2    | 4    | fast: 4→2→4, slow: 3→2 |
| 1     | 4    | 4    | meet at 4 |
| 2     | 0    | 4    | reset slow |
| 2     | 1    | 2    | |
| 2     | 3    | 4    | |
| 2     | 2    | 2    | meet → answer 2 |

## Complexity

- **Time:** O(n). Each phase takes at most a linear number of steps before the pointers meet.
- **Space:** O(1). Only two integer pointers.

## Edge Cases

- Duplicate appears many times, e.g. `[2, 2, 2, 2, 2]` → still 2.
- Smallest input `[1, 1]` → 1.
- Duplicate is the largest value `n`.
- Constraint `values in 1..n` is essential; with a 0 value, index 0 could loop to itself.

## Tips & Tricks

- Recognize it: "n + 1 numbers in range 1..n", "don't modify", "O(1) space" → Floyd's cycle.
- Remember: *value = next pointer*. Start from index 0 because nothing points back to it.
- Common mistake: in phase 2, resetting `fast` instead of `slow`, or moving `fast` two steps.
- If modifying is allowed, the negation-marking trick (`nums[abs(x)] *= -1`) is simpler.
- Binary search on the value range (count `≤ mid`) is another O(n log n), O(1) option.

## Interview Follow-ups

- Prove that a duplicate must exist (pigeonhole).
- Find **all** duplicates where each appears at most twice (LeetCode 442, index marking).
- Find both the missing and the repeated number in `1..n` (XOR or math equations).
- Why can't you use XOR of `1..n` here? (The duplicate may appear more than twice.)
