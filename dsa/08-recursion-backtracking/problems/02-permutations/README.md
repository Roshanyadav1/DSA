---
title: Permutations
slug: permutations
difficulty: Medium
order: 2
patterns: [backtracking, recursion]
companies: [Microsoft, LinkedIn, Meta, Amazon, Bloomberg]
leetcode: https://leetcode.com/problems/permutations/
---

## Problem

Given an array `nums` of **distinct** integers, return **all possible permutations** (orderings).
Any output order is accepted.

## Examples

```text
Input:  nums = [1,2,3]
Output: [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]
Explanation: 3! = 6 orderings.
```

```text
Input:  nums = [0,1]
Output: [[0,1],[1,0]]
```

```text
Input:  nums = [1]
Output: [[1]]
```

## Constraints

- `1 <= nums.length <= 6`
- `-10 <= nums[i] <= 10`
- All integers are unique.

## Intuition

Build the permutation **position by position**. For position 0 you have `n` choices, for position 1
you have `n − 1` remaining choices, and so on → `n!` leaves. Unlike subsets, **order matters** and
every element must be used exactly once, so at each level we loop over **all** elements and skip the
ones already used.

```text
                        []
          /             |              \
        [1]            [2]             [3]          level 1: 3 choices
       /   \          /   \           /   \
    [1,2] [1,3]    [2,1] [2,3]     [3,1] [3,2]      level 2: 2 choices
      |     |        |     |         |     |
  [1,2,3][1,3,2] [2,1,3][2,3,1] [3,1,2][3,2,1]      level 3: 1 choice → leaf
```

## Approach 1: Brute Force

Generate all `nⁿ` sequences of length `n` (each position any element), then keep only those with all
distinct elements.

- Time: **O(n · nⁿ)** — 6⁶ = 46,656 for n = 6 (works, but wasteful and doesn't scale).
- Space: **O(n)**.

(Alternatively, `std::next_permutation` on the sorted array generates them in O(n · n!) — good to
mention.)

## Approach 2: Optimal

Backtracking with a `used[]` array:

1. If `path.size() == n` → record a copy and return.
2. For each index `i` in `0..n−1`:
   1. If `used[i]`, skip.
   2. **Choose:** `used[i] = true`, `path.push_back(nums[i])`.
   3. **Explore:** recurse.
   4. **Un-choose:** `path.pop_back()`, `used[i] = false`.

(Alternative: swap-based — fix position `k` by swapping each `nums[i]` (i ≥ k) into it, recurse on
`k+1`, swap back. Uses no `used[]` array.)

## Dry Run

`nums = [1,2,3]` — first few steps

| depth | path | used | loop i | action |
|---|---|---|---|---|
| 0 | [] | F F F | 0 | choose 1 |
| 1 | [1] | T F F | 0 skip, 1 | choose 2 |
| 2 | [1,2] | T T F | 2 | choose 3 |
| 3 | [1,2,3] | T T T | – | **record [1,2,3]**, return |
| 2 | [1,2] | T T F | – | un-choose 3, loop ends, return |
| 1 | [1] | T F F | 2 | un-choose 2, choose 3 |
| 2 | [1,3] | T F T | 1 | choose 2 |
| 3 | [1,3,2] | T T T | – | **record [1,3,2]** |
| … | … | … | … | continues with 2 then 3 at depth 0 |

## Complexity

- **Time: O(n · n!)** — n! leaves, O(n) to copy each (internal nodes add only a constant factor).
- **Space: O(n)** for recursion, `path` and `used` (excluding the n! × n output).

## Edge Cases

- Single element → one permutation.
- n = 6 → 720 permutations (fine).
- Negative numbers — irrelevant to the algorithm.
- With duplicates (Permutations II) you'd output repeats → needs sorting + skip rule.

## Follow-ups & Interview Tips

- *Permutations II* ([LeetCode 47](https://leetcode.com/problems/permutations-ii/)): sort, then skip
  `i` if `nums[i] == nums[i−1] && !used[i−1]` (only use equal values in left-to-right order).
- *Next Permutation* ([LeetCode 31](https://leetcode.com/problems/next-permutation/)) — in-place O(n)
  successor; classic follow-up.
- *k-th permutation* ([LeetCode 60](https://leetcode.com/problems/permutation-sequence/)) — factorial
  number system, no enumeration.
- Contrast with subsets: subsets = "take/skip" (2 branches), permutations = "which element next"
  (up to n branches).

## Related Problems

- [Permutations II](https://leetcode.com/problems/permutations-ii/)
- [Next Permutation](https://leetcode.com/problems/next-permutation/)
- [Subsets](../01-subsets/)
- [Letter Case Permutation](https://leetcode.com/problems/letter-case-permutation/)
- [Permutations of a given string (GFG)](https://www.geeksforgeeks.org/problems/permutations-of-a-given-string2041/1)
