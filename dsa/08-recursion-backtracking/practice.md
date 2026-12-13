---
title: Recursion & Backtracking – Practice Set
type: practice
---

## Easy

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Fibonacci Number | Plain recursion (+ memo) | https://leetcode.com/problems/fibonacci-number/ | Draw the tree; then memoize. |
| 2 | Power of Two | Recursion | https://leetcode.com/problems/power-of-two/ | `n == 1` base; recurse on `n / 2` if even. |
| 3 | Reverse String | Recursion with two indices | https://leetcode.com/problems/reverse-string/ | Swap ends, recurse inward. |
| 4 | Pow(x, n) | Fast exponentiation | https://leetcode.com/problems/powx-n/ | Halve n; watch `INT_MIN`. |
| 5 | Merge Two Sorted Lists (recursive) | Recursion on lists | https://leetcode.com/problems/merge-two-sorted-lists/ | Smaller head + merge(rest). |
| 6 | Binary Watch | Backtracking / enumeration | https://leetcode.com/problems/binary-watch/ | Choose which LEDs are on. |

## Medium

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Subsets | Take / skip | https://leetcode.com/problems/subsets/ | 2 choices per element. |
| 2 | Subsets II | Skip duplicates at same level | https://leetcode.com/problems/subsets-ii/ | Sort; skip `nums[i]==nums[i-1]` when `i > start`. |
| 3 | Permutations | used[] array | https://leetcode.com/problems/permutations/ | Choose any unused element. |
| 4 | Combination Sum | Start index + reuse | https://leetcode.com/problems/combination-sum/ | Recurse with `i`, not `i+1`. |
| 5 | Combinations | Start index | https://leetcode.com/problems/combinations/ | Prune when not enough numbers remain. |
| 6 | Letter Combinations of a Phone Number | Level per digit | https://leetcode.com/problems/letter-combinations-of-a-phone-number/ | Each level = one digit. |
| 7 | Generate Parentheses | Constrained choices | https://leetcode.com/problems/generate-parentheses/ | Add '(' if open < n; ')' if close < open. |
| 8 | Word Search | Grid DFS + mark/unmark | https://leetcode.com/problems/word-search/ | Temporarily overwrite the cell. |
| 9 | Palindrome Partitioning | Cut positions | https://leetcode.com/problems/palindrome-partitioning/ | Only recurse after a palindromic prefix. |

## Hard

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | N-Queens | Constraint placement | https://leetcode.com/problems/n-queens/ | Track cols, `r-c` and `r+c` diagonals. |
| 2 | N-Queens II | Count solutions | https://leetcode.com/problems/n-queens-ii/ | Same as above, count instead of build. |
| 3 | Sudoku Solver | Constraint placement | https://leetcode.com/problems/sudoku-solver/ | Row/col/box bitmasks. |
| 4 | Word Search II | Backtracking + Trie | https://leetcode.com/problems/word-search-ii/ | Walk the trie while walking the grid. |
| 5 | Rat in a Maze (GFG) | Grid paths | https://www.geeksforgeeks.org/problems/rat-in-a-maze-problem/1 | Try D, L, R, U in lexicographic order. |
| 6 | Expression Add Operators | Backtracking with running value | https://leetcode.com/problems/expression-add-operators/ | Keep last operand to undo multiplication. |

## Revision Plan

| Day | What to do |
|---|---|
| Day 1 | Easy 1–4 to get comfortable with base cases and the call stack. Draw the recursion tree for fib(5). |
| Day 3 | Medium 1, 3, 4 (subsets, permutations, combination sum). Write the choose/explore/un-choose template from memory. |
| Day 7 | Medium 2, 5–9. Focus on duplicate handling and pruning. |
| Day 21 | Hard 1 and 3 (N-Queens, Sudoku) under a timer; re-solve Subsets II and Combination Sum II from scratch. |
