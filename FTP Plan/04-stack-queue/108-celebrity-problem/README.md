---
title: "Celebrity problem"
number: 108
slug: 108-celebrity-problem
level: Advanced
difficulty: Medium
patterns: [stack, elimination, matrix]
link: https://www.geeksforgeeks.org/problems/the-celebrity-problem/1
---

## Problem

There are `n` people at a party, numbered `0..n-1`. `M[i][j] = 1` means person `i` knows person
`j`. A **celebrity** is known by everyone else but knows no one. Return the celebrity's index, or
`-1` if there is none. (There can be at most one.)

## Example

```text
M = [[0,1,0],
     [0,0,0],
     [0,1,0]]
Output: 1      (0 and 2 know 1; 1 knows nobody)

M = [[0,1],
     [1,0]]
Output: -1
```

## Approach

One `knows(a, b)` query always **eliminates** someone. If `a` knows `b`, then `a` is not a
celebrity (a celebrity knows no one). Otherwise `b` is not a celebrity (everyone knows the
celebrity). So `n - 1` comparisons leave a single candidate, which we then verify.

Brute force: for each person check their whole row and column. That is O(n²).

1. Push all `n` people on a stack.
2. While size > 1: pop `a`, pop `b`. Push `b` if `M[a][b]`, else push `a`.
3. The candidate `c` is the remaining element.
4. Verify: for every `i != c`, require `M[c][i] == 0` and `M[i][c] == 1`. Otherwise return `-1`.

## Dry Run

First example, stack = [0, 1, 2] (top = 2)

| step | a | b | M[a][b] | eliminated | stack after |
|---|---|---|---|---|---|
| 1 | 2 | 1 | 1 | 2 | [0, 1] |
| 2 | 1 | 0 | 0 | 0 | [1] |
| verify c = 1 | row 1 = [0,0,0] ✓ | column 1: M[0][1]=1, M[2][1]=1 ✓ | | | answer **1** |

## Complexity

- **Time:** O(n). n-1 eliminations plus 2(n-1) verification checks.
- **Space:** O(n) for the stack. The two-pointer version (`l = 0`, `r = n-1`) needs O(1).

## Edge Cases

- `n = 1` → person 0 is trivially the celebrity.
- No celebrity: the candidate fails verification, so **always verify**.
- Everyone knows everyone → `-1`.
- Ignore the diagonal `M[i][i]` (it may be 0 or 1 depending on the source).

## Tips & Tricks

- "Find the unique element satisfying a pairwise relation" means elimination: each comparison discards one.
- The verification step is not optional. Elimination only proves "nobody else can be it".
- Two-pointer variant: `if knows(l, r) l++; else r--;`, which gives the same logic with O(1) space.
- Count the API calls if asked. Elimination plus verification uses at most 3(n-1).

## Interview Follow-ups

- Do it in O(1) extra space (two pointers or a single candidate variable).
- `knows()` is an expensive API (LeetCode 277). Minimize calls and cache results.
- Find the town judge (LeetCode 997): the same idea with in/out degree counting.
- What if there can be multiple "almost celebrities" (known by at least k people)?
