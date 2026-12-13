---
title: "Tower of Hanoi"
number: 116
slug: 116-tower-of-hanoi
level: Basic
visualizer: tower-of-hanoi
difficulty: Easy
patterns: [recursion, divide-and-conquer]
link: https://www.geeksforgeeks.org/problems/tower-of-hanoi-1587115621/1
---

## Problem

There are three rods (`A` = source, `B` = helper, `C` = destination) and `n` disks of different
sizes stacked on rod `A`, largest at the bottom. Move the whole stack to rod `C` so that:

- only one disk moves at a time (the top disk of some rod),
- a larger disk is never placed on top of a smaller one.

**Output:** the sequence of moves and the total number of moves.

## Example

```text
Input:  n = 2
Output:
Move disk 1 from A to B
Move disk 2 from A to C
Move disk 1 from B to C
Total moves: 3

Input:  n = 3
Total moves: 7
```

## Approach

**Intuition:** the largest disk `n` can only move when all `n-1` smaller disks are out of the way,
stacked on the helper rod. So the plan is forced:

1. Move the top `n-1` disks from `from` to `via` (using `to` as helper), recursively.
2. Move disk `n` from `from` to `to`.
3. Move the `n-1` disks from `via` onto `to` (using `from` as helper), recursively.
4. Base case: `n == 0` does nothing.

Trust the recursion: you never have to think about how the `n-1` stack moves, only that it can.
Moves satisfy `T(n) = 2·T(n-1) + 1`, so `T(n) = 2^n - 1`.

## Dry Run

`hanoi(3, A, C, B)`

| # | Move | Why |
|---|------|-----|
| 1 | 1: A → C | moving top 2 disks A → B |
| 2 | 2: A → B | |
| 3 | 1: C → B | top 2 now on B |
| 4 | 3: A → C | largest disk to its final rod |
| 5 | 1: B → A | moving 2 disks B → C |
| 6 | 2: B → C | |
| 7 | 1: A → C | done, 7 = 2³ − 1 moves |

## Complexity

- **Time:** `O(2^n)`, exactly `2^n - 1` moves are printed (and this is provably minimal).
- **Space:** `O(n)` recursion depth.

## Edge Cases

- `n = 0` → no moves.
- `n = 1` → one move, `A → C`.
- Large `n` (e.g. 64): printing is impossible, but the count `2^n - 1` can still be returned (watch overflow).

## Tips & Tricks

- Recognize it: "move a stack under an ordering rule" → solve for `n-1`, do one step, solve for `n-1` again.
- Remember the rod rotation: `(from, to, via)` → first call `(from, via, to)`, last call `(via, to, from)`.
- Disk `k` moves `2^(n-k)` times; disk 1 moves every other step.
- Common mistake: mixing up the helper and destination arguments in the recursive calls.

## Interview Follow-ups

- Return only the number of moves for `n` up to 60 (`(1LL << n) - 1`).
- Iterative solution: disk 1 cycles in a fixed direction; every other move is the only legal non-disk-1 move.
- Four rods (Reve's puzzle, Frame–Stewart algorithm).
- Find which move is the `k`-th one without simulating everything.
