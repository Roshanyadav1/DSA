---
title: Recursion & Backtracking
slug: recursion-backtracking
order: 5
summary: Learn to trust recursion on smaller inputs, then use choose-explore-unchoose backtracking to search permutations, subsets, grids, boards, and graphs.
---

## Overview

This section starts with simple recursion (a function solving a smaller copy of itself) and builds
up to backtracking, where you explore a tree of choices and undo each choice when it leads nowhere.
Most of the later problems use one template: **choose → explore → un-choose**.

- **Plain recursion:** base case + smaller subproblem (factorial, digit sum, Tower of Hanoi).
- **Memoization:** cache overlapping subproblems (Fibonacci, subset sum, Word Break II).
- **Divide and conquer:** halve the input each call (fast power).
- **Take / skip recursion:** two branches per element (subsets, subset sum).
- **Permutation backtracking:** `n` branches per level with a `used[]` array (permutations).
- **Grid DFS + backtracking:** mark visited, recurse to neighbours, unmark (rat in a maze, word search, knight's tour).
- **Constraint satisfaction:** prune with O(1) conflict checks (N-Queens, Sudoku, M-coloring, crossword).
- **Prefix partitioning:** choose a valid prefix, recurse on the rest (Word Break II, palindrome partitioning).

## Problems

| # | Problem | Level | Difficulty | Pattern | Animated |
|---|---------|-------|------------|---------|----------|
| 111 | [Factorial of a number](./111-factorial-of-a-number/) | Basic | Easy | recursion | |
| 112 | [Fibonacci sequence](./112-fibonacci-sequence/) | Basic | Easy | memoization | |
| 113 | [Sum of digits](./113-sum-of-digits/) | Basic | Easy | digit-extraction | |
| 114 | [Power function (x^n)](./114-power-function/) | Basic | Medium | fast-exponentiation | |
| 115 | [Print all permutations of a string](./115-print-all-permutations-of-a-string/) | Basic | Medium | backtracking | |
| 116 | [Tower of Hanoi](./116-tower-of-hanoi/) | Basic | Easy | divide-and-conquer | ▶ |
| 117 | [Nth term of recursive sequence](./117-nth-term-of-recursive-sequence/) | Basic | Easy | recursion | |
| 118 | [Rat in a maze](./118-rat-in-a-maze/) | Intermediate | Medium | grid backtracking | |
| 119 | [N-Queens problem](./119-n-queens-problem/) | Intermediate | Hard | constraint-satisfaction | ▶ |
| 120 | [Sudoku solver](./120-sudoku-solver/) | Intermediate | Hard | constraint-satisfaction | |
| 121 | [Generate balanced parentheses](./121-generate-balanced-parentheses/) | Intermediate | Medium | backtracking | |
| 122 | [Word search in grid](./122-word-search-in-grid/) | Intermediate | Medium | grid backtracking | |
| 123 | [Subset sum problem](./123-subset-sum-problem/) | Intermediate | Medium | take/skip + memoization | |
| 124 | [Print all subsets of a set](./124-print-all-subsets-of-a-set/) | Intermediate | Medium | take/skip backtracking | ▶ |
| 125 | [Knight’s tour problem](./125-knights-tour-problem/) | Advanced | Hard | backtracking + heuristic | |
| 126 | [Hamiltonian path problem](./126-hamiltonian-path-problem/) | Advanced | Hard | graph backtracking | |
| 127 | [Word Break II (backtracking)](./127-word-break-ii/) | Advanced | Hard | prefix backtracking + memo | |
| 128 | [Palindrome partitioning (backtracking)](./128-palindrome-partitioning/) | Advanced | Medium | prefix backtracking | |
| 129 | [M Coloring Problem (Graph + Backtracking)](./129-m-coloring-problem/) | Advanced | Medium | constraint-satisfaction | |
| 130 | [Solve crossword puzzle](./130-solve-crossword-puzzle/) | Advanced | Hard | constraint-satisfaction | |

## Study Order & Tips

**Suggested order:**

1. Recursion basics: 111 → 113 → 112 → 114 → 117 → 116 (trace each call stack on paper once).
2. Core backtracking templates: 124 (subsets) → 123 (subset sum) → 115 (permutations) → 121 (parentheses).
3. Grid search: 118 (rat in a maze) → 122 (word search).
4. Constraint problems: 119 (N-Queens) → 120 (Sudoku) → 129 (M-coloring) → 130 (crossword).
5. String partitioning: 128 (palindrome partitioning) → 127 (Word Break II).
6. Path search on graphs: 126 (Hamiltonian path) → 125 (knight's tour).

**Tips:**

- Write the **base case first**, then assume the recursive call already works for a smaller input ("leap of faith").
- Every backtracking step must be undone exactly: whatever you push, mark, or write before the recursive call, you pop, unmark, or erase after it.
- Draw the recursion tree for a tiny input (`n = 3`); the number of leaves tells you the complexity (`2^n` subsets, `n!` permutations).
- Prune early: check constraints **before** recursing (N-Queens diagonals, Sudoku masks, `close < open` for parentheses).
- If the same `(index, remaining)` state can be reached by different paths, add memoization; that is how recursion turns into DP.
- Return `bool` from the recursion when one solution is enough (Sudoku, knight's tour, M-coloring) so the search stops immediately.
- Order your choices smartly: sorted order gives lexicographic output for free, and "most constrained first" (Warnsdorff, MRV) can make exponential searches finish instantly.
