---
title: Word Search
slug: word-search
difficulty: Medium
order: 4
patterns: [backtracking, dfs, matrix]
companies: [Amazon, Microsoft, Meta, Snap, Bloomberg]
leetcode: https://leetcode.com/problems/word-search/
---

## Problem

Given an `m × n` grid of characters `board` and a string `word`, return `true` if `word` can be
formed by a path of **horizontally or vertically adjacent** cells, where **each cell is used at most
once** in the path.

## Examples

```text
board = [["A","B","C","E"],
         ["S","F","C","S"],
         ["A","D","E","E"]]

Input:  word = "ABCCED"
Output: true
Explanation: A(0,0) → B(0,1) → C(0,2) → C(1,2) → E(2,2) → D(2,1)
```

```text
Input:  same board, word = "SEE"
Output: true
Explanation: S(1,3) → E(2,3) → E(2,2)
```

```text
Input:  same board, word = "ABCB"
Output: false
Explanation: the B at (0,1) would have to be reused.
```

## Constraints

- `1 <= m, n <= 6`
- `1 <= word.length <= 15`
- `board` and `word` consist of English letters (upper and lower case).

## Intuition

We need to find **a path** that spells the word; at each step there are up to 4 directions to try,
and a wrong turn means we have to back up and try another direction → **DFS with backtracking**.

"Each cell used at most once" → mark the current cell as visited while it's on the path, and
**unmark it when backtracking**, so other paths can still use it.

```text
 A  B  C  E        path for "ABCCED":
 S  F  C  S        (0,0)A → (0,1)B → (0,2)C
 A  D  E  E                             ↓
                   (2,1)D ← (2,2)E ← (1,2)C
```

## Approach 1: Brute Force

Enumerate **all** simple paths starting from every cell (without checking letters along the way)
and compare each path's string with `word`. Exponential with no pruning — hopeless even for 6×6.

- Time: **O(m·n · 4^(m·n))** in the worst case.
- Space: **O(m·n)**.

## Approach 2: Optimal

DFS with backtracking and early mismatch pruning:

1. For every cell `(r, c)`: if `dfs(r, c, 0)` returns true → return true.
2. `dfs(r, c, k)` — "can I match `word[k..]` starting at `(r, c)`?":
   1. If `r, c` out of bounds or `board[r][c] != word[k]` → return false (**prune**).
   2. If `k == word.size() − 1` → return true (last letter matched).
   3. **Choose:** `saved = board[r][c]`; `board[r][c] = '#'` (visited marker, no extra array).
   4. **Explore:** try the 4 neighbours with `k + 1`; stop at the first success.
   5. **Un-choose:** `board[r][c] = saved`.
3. Return false.

Extra pruning tricks: if `word` is longer than `m·n`, or the board doesn't contain enough of some
letter, return false immediately. If the last letter of `word` is rarer than the first, search the
reversed word.

## Dry Run

`word = "ABCCED"` starting from (0,0)

| k | cell | board char | word[k] | match? | next tries |
|---|---|---|---|---|---|
| 0 | (0,0) | A | A | yes, mark | down (1,0)=S ✗, up ✗, right (0,1) |
| 1 | (0,1) | B | B | yes, mark | down (1,1)=F ✗, up ✗, right (0,2) |
| 2 | (0,2) | C | C | yes, mark | down (1,2) |
| 3 | (1,2) | C | C | yes, mark | down (2,2) |
| 4 | (2,2) | E | E | yes, mark | down ✗ (out), up (1,2)='#' ✗, right (2,3)=E ✗ (need D), left (2,1) |
| 5 | (2,1) | D | D | yes, k = last | **return true** |

## Complexity

- **Time: O(m · n · 3^L)** where L = word length: we start from each cell, and after the first step
  each cell has at most 3 unvisited directions (we never go back to where we came from).
- **Space: O(L)** recursion depth (marking in place needs no extra visited array).

## Edge Cases

- Single-cell board and single-letter word.
- Word longer than the number of cells → false.
- Word that needs to revisit a cell ("ABCB") → false thanks to the `'#'` marker.
- Case sensitivity: 'a' ≠ 'A'.
- Always restore the board — the caller may reuse it.

## Follow-ups & Interview Tips

- *Many words?* [Word Search II](https://leetcode.com/problems/word-search-ii/): build a **Trie** of the
  words and DFS once per cell, walking the trie alongside the grid.
- Mention why you mark in place: saves an O(m·n) visited array; but you must restore it.
- Explain the `3^L` (not `4^L`) bound — shows you understand the branching factor.

## Related Problems

- [Word Search II](https://leetcode.com/problems/word-search-ii/)
- [Number of Islands](https://leetcode.com/problems/number-of-islands/)
- [N-Queens](../05-n-queens/)
- [Rat in a Maze (GFG)](https://www.geeksforgeeks.org/problems/rat-in-a-maze-problem/1)
