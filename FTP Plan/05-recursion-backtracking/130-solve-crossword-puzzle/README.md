---
title: "Solve crossword puzzle"
number: 130
slug: 130-solve-crossword-puzzle
level: Advanced
difficulty: Hard
patterns: [backtracking, matrix, constraint-satisfaction]
link: https://www.hackerrank.com/challenges/crossword-puzzle/problem
---

## Problem

A `10 × 10` grid contains `+` (blocked) and `-` (empty) cells. The empty cells form horizontal and
vertical **slots** (maximal runs of 2+ consecutive `-`). Given a list of words (separated by `;`),
fill every slot with a distinct word so that crossing slots agree on their shared letter. Print the
filled grid (a solution is guaranteed).

## Example

```text
Input grid:          Output grid:
+-++++++++           +L++++++++
+-++++++++           +O++++++++
+-++++++++           +N++++++++
+-----++++           +DELHI++++
+-+++-++++           +O+++C++++
+-+++-++++           +N+++E++++
+++++-++++           +++++L++++
++------++           ++ANKARA++
+++++-++++           +++++N++++
+++++-++++           +++++D++++
Words: LONDON;DELHI;ICELAND;ANKARA
```

## Approach

**Intuition:** the puzzle is a matching problem between **slots** and **words**. First scan the grid
once and list every slot (start cell, direction, length). Then fill slots one by one: for the current
slot try every unused word of the same length whose letters agree with letters already written by
crossing words. Write it, recurse to the next slot, and if that fails erase **only the cells this
word wrote** (cells shared with an earlier word must keep their letter).

Brute force: try every permutation of words over slots and validate at the end, `O(k! · L)`.

1. Find slots: in every row, each maximal run of `-` with length ≥ 2 is a horizontal slot; same per column for vertical slots.
2. `solve(k)`: if `k == slots.size()`, return `true`.
3. For each unused word with `len == slot.len`: check every cell is `-` or already equals the word's letter.
4. Write the letters, remembering which cells changed from `-`; mark the word used; recurse.
5. On failure, restore the changed cells to `-` and unmark the word. Return `false` if nothing fits.

## Dry Run

Slots found in scan order (horizontal first): H(3,1,len 5), H(7,2,len 6), V(0,1,len 6), V(3,5,len 7).

| slot | candidates by length | fits? | placed |
|------|----------------------|-------|--------|
| H(3,1) len 5 | DELHI | yes (all empty) | DELHI |
| H(7,2) len 6 | LONDON, ANKARA | LONDON yes | LONDON (tentative) |
| V(0,1) len 6 | ANKARA | row 3 needs D, ANKARA[3] = 'A' ✗ | backtrack: erase LONDON |
| H(7,2) len 6 | ANKARA | yes | ANKARA |
| V(0,1) len 6 | LONDON | LONDON[3] = 'D' ✓ | LONDON |
| V(3,5) len 7 | ICELAND | [0] = 'I' (DELHI) ✓, [4] = 'A' (ANKARA) ✓ | done |

## Complexity

- **Time:** `O(k! · L)` worst case for `k` words of length up to `L`; the length filter and crossing letters prune almost everything in practice.
- **Space:** `O(k)` recursion depth plus the slot list; the grid is edited in place.

## Edge Cases

- Several words with the same length: only the crossing letters decide between them.
- A cell shared by two slots: never erase it when backtracking the second word (track changed cells).
- Single-cell gaps (`-` with no neighbours) are not slots; skip runs of length 1.

## Tips & Tricks

- Recognize it: "assign items to positions under consistency constraints" → backtracking over slots.
- Extract slots first; it separates grid parsing from the search and makes the code much cleaner.
- Fill the most constrained slot first (fewest same-length words, or most crossings) for speed.
- Common mistake: restoring every cell of the slot to `-`, which wipes letters of crossing words.

## Interview Follow-ups

- Return whether the puzzle is solvable, or count the number of solutions.
- Larger grids with a big dictionary: index words by (length, position, letter) to filter fast.
- Check if a word can be placed in a crossword (LeetCode 2018).
