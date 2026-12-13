---
title: Longest Common Subsequence
slug: longest-common-subsequence
difficulty: Medium
order: 4
patterns: [dynamic-programming, 2d-dp, strings, lcs]
companies: [Google, Amazon, Microsoft, Meta, Bloomberg]
leetcode: https://leetcode.com/problems/longest-common-subsequence/
visualizer: lcs
---

## Problem

Given two strings `text1` and `text2`, return the length of their **longest common
subsequence**. A subsequence keeps characters in their original order but may delete any of
them (`"ace"` is a subsequence of `"abcde"`; `"aec"` is not). If nothing is common, return 0.

## Examples

```text
Input:  text1 = "abcde", text2 = "ace"
Output: 3
Explanation: "ace" appears in both, in order.
```

```text
Input:  text1 = "abc", text2 = "abc"
Output: 3
Explanation: The whole string is common.
```

```text
Input:  text1 = "abc", text2 = "def"
Output: 0
Explanation: No character is shared.
```

## Constraints

- `1 <= text1.length, text2.length <= 1000`
- Both strings contain only lowercase English letters.

## Intuition

Compare the strings **from the end** (or start) one character at a time. Let `i` and `j` be
the lengths of the prefixes we still consider.

- If `text1[i-1] == text2[j-1]` → that character can be the last char of the LCS:
  `1 + LCS(i-1, j-1)`.
- Otherwise at least one of the two last characters is not in the LCS → drop one:
  `max(LCS(i-1, j), LCS(i, j-1))`.

Two sequences + "longest common / matching" → **2D DP over prefixes**.

| Step | Answer |
|---|---|
| State | `dp[i][j]` = LCS length of `text1[0..i-1]` and `text2[0..j-1]` |
| Transition | match: `dp[i-1][j-1] + 1`; else `max(dp[i-1][j], dp[i][j-1])` |
| Base case | `dp[0][j] = dp[i][0] = 0` (empty prefix) |
| Order | `i = 1..n`, `j = 1..m` (row by row, left to right) |
| Answer | `dp[n][m]` |

## Approach 1: Brute Force

Option A: generate all `2^n` subsequences of `text1` and check each against `text2` → `O(2^n · m)`.

Option B: **plain recursion** on the transition:

```cpp
int lcs(int i, int j) {                      // prefixes of length i and j
    if (i == 0 || j == 0) return 0;
    if (a[i - 1] == b[j - 1]) return 1 + lcs(i - 1, j - 1);
    return max(lcs(i - 1, j), lcs(i, j - 1));
}
```

Worst case (no matches) branches twice per call → `O(2^(n+m))`. The pair `(i-1, j-1)` is
reached from both `(i-1, j)` and `(i, j-1)` → overlapping subproblems.

## Approach 2: Optimal

### 2a. Memoization

1. `memo[n+1][m+1]` filled with `-1`.
2. `lcs(i, j)`: if `i == 0 || j == 0` return 0; if cached return it.
3. Compute via the transition above; store; return.
4. `(n+1)(m+1)` states, O(1) each → `O(n·m)`.

### 2b. Tabulation

1. `dp[n+1][m+1]` filled with 0 (row 0 and column 0 are the base cases).
2. For `i = 1..n`, `j = 1..m`:
   - match → `dp[i][j] = dp[i-1][j-1] + 1` (diagonal)
   - else → `dp[i][j] = max(dp[i-1][j], dp[i][j-1])` (up / left)
3. Return `dp[n][m]`.

### 2c. Space-optimised

Row `i` uses only row `i-1` → keep `prev` and `cur` rows of size `m+1`, swap after each `i`.
Space `O(m)` (pick the shorter string as `text2` for `O(min(n, m))`).

### Reconstructing the LCS string

Start at `(n, m)`: if chars match, take it and go diagonal; else move toward the larger of
`dp[i-1][j]` / `dp[i][j-1]`. Reverse the collected chars. (Needs the full 2D table.)

## Dry Run

`text1 = "abcde"` (rows), `text2 = "ace"` (columns). Each cell: ↖ = match (+1 diagonal),
otherwise max(up, left).

| | "" | a | c | e |
|---|---|---|---|---|
| **""** | 0 | 0 | 0 | 0 |
| **a** | 0 | 1 ↖ | 1 | 1 |
| **b** | 0 | 1 | 1 | 1 |
| **c** | 0 | 1 | 2 ↖ | 2 |
| **d** | 0 | 1 | 2 | 2 |
| **e** | 0 | 1 | 2 | **3 ↖** |

Step-by-step for a few cells:

| (i, j) | chars | match? | computation | dp[i][j] |
|---|---|---|---|---|
| (1,1) | a / a | yes | dp[0][0] + 1 | 1 |
| (1,2) | a / c | no | max(dp[0][2]=0, dp[1][1]=1) | 1 |
| (2,1) | b / a | no | max(dp[1][1]=1, dp[2][0]=0) | 1 |
| (3,2) | c / c | yes | dp[2][1] + 1 | 2 |
| (4,3) | d / e | no | max(dp[3][3]=2, dp[4][2]=2) | 2 |
| (5,3) | e / e | yes | dp[4][2] + 1 | **3** |

Backtracking from (5,3): e ↖ (4,2) → up to (3,2): c ↖ (2,1) → up to (1,1): a ↖ → `"ace"`.

## Complexity

| Version | Time | Space |
|---|---|---|
| Recursion | O(2^(n+m)) | O(n+m) stack |
| Memoization | O(n·m) | O(n·m) + O(n+m) stack |
| Tabulation | O(n·m) | O(n·m) |
| Two rows | O(n·m) | O(min(n, m)) |

For `n = m = 1000`: 1e6 cells — fast.

## Edge Cases

- No common characters → 0.
- Identical strings → length of the string.
- One string is a subsequence of the other → length of the shorter.
- Repeated characters (`"aaaa"`, `"aa"`) → 2; the table handles duplicates naturally.

## Follow-ups & Interview Tips

- **Edit Distance:** same table; mismatch → `1 + min(insert dp[i][j-1], delete dp[i-1][j],
  replace dp[i-1][j-1])`.
- **Shortest Common Supersequence:** `n + m - LCS`.
- **Min deletions to make two strings equal:** `n + m - 2·LCS`.
- **Longest Palindromic Subsequence:** `LCS(s, reverse(s))`.
- **Longest Common Substring** (contiguous!): on mismatch set `dp[i][j] = 0`, track the max cell.
- Draw the table in the interview; explain the diagonal vs up/left moves — it is the clearest way
  to show correctness.

## Related Problems

- [Edit Distance](https://leetcode.com/problems/edit-distance/)
- [Delete Operation for Two Strings](https://leetcode.com/problems/delete-operation-for-two-strings/)
- [Shortest Common Supersequence](https://leetcode.com/problems/shortest-common-supersequence/)
- [Longest Palindromic Subsequence](https://leetcode.com/problems/longest-palindromic-subsequence/)
- [Uncrossed Lines](https://leetcode.com/problems/uncrossed-lines/)
