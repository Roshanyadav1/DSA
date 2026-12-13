---
title: "Minimum window substring"
number: 55
slug: 055-minimum-window-substring
level: Intermediate
difficulty: Hard
patterns: [sliding-window, frequency-count]
link: https://leetcode.com/problems/minimum-window-substring/
---

## Problem

Given strings `s` and `t`, return the **shortest substring of `s`** that contains every character of
`t`, **including duplicates**. Return `""` if no such window exists. The answer is unique on LeetCode.

- **Input:** `s`, `t` (`1 ≤ |s|, |t| ≤ 10⁵`, upper/lowercase letters).
- **Output:** the minimum window.

## Example

```text
Input:  s = "ADOBECODEBANC", t = "ABC"
Output: "BANC"

Input:  s = "a", t = "aa"
Output: ""      (s has only one 'a')
```

## Approach

**Intuition:** use a **variable sliding window**. Expand `r` until the window covers `t`, then shrink
`l` as far as possible while it still covers `t`, recording the smallest valid window. Keep a counter
`missing` = how many characters of `t` are still needed, so "is the window valid?" is an O(1) check
(`missing == 0`) instead of comparing two tables.

Brute force: check every substring against `t`'s counts, O(n²·k) or O(n³).

1. `need[128]` = counts of `t`; `missing = |t|`; `l = 0`.
2. For each `r`: if `need[s[r]] > 0`, `missing--`; then `need[s[r]]--` (it may go negative = surplus).
3. While `missing == 0`:
   1. Record `[l, r]` if shorter than the best.
   2. `need[s[l]]++`; if it becomes `> 0`, a required char left, so `missing++`. Then `l++`.
4. Return the best window or `""`.

## Dry Run

`s = "ADOBECODEBANC"`, `t = "ABC"` (showing only moments where `missing` hits 0)

| r | s[r] | window before shrink | shrink to | best |
|---|---|---|---|---|
| 5 | C | ADOBEC | ADOBEC (A is needed) | ADOBEC (6) |
| 10 | A | DOBECODEBA | CODEBA | ADOBEC (6) |
| 12 | C | ODEBANC | BANC | **BANC (4)** |

At `r = 10` the window `DOBECODEBA` holds two B's, so the left B is surplus: shrinking drops D, O, B,
E and stops at `C` (dropping it would make `missing = 1`). At `r = 12` it drops O, D, E and stops at
`BANC`.

## Complexity

- **Time:** O(|s| + |t|), since `l` and `r` each move at most `|s|` times.
- **Space:** O(1), a fixed 128-entry table (O(k) for alphabet size k).

## Edge Cases

- `|t| > |s|`: `""`.
- Duplicates in `t` (`"aa"`): the window must contain both.
- `t` equals `s`: the whole string.
- Case-sensitive: `'a'` ≠ `'A'`.

## Tips & Tricks

- "Smallest substring containing all of ..." means **expand right, shrink left** sliding window.
- The `missing` counter is the key trick; negative `need` values just mean surplus.
- Record the window as `(start, len)` and call `substr` once at the end, not inside the loop.
- Update the answer **inside** the shrink loop, before removing `s[l]`.
- Same template solves #61 (smallest window containing all characters of another string).

## Interview Follow-ups

- Smallest window containing all **distinct** characters of `s` itself.
- Minimum window **subsequence** (LeetCode 727): order matters, two pointers / DP.
- Count all windows that contain `t` (each valid `l` contributes `n - r`).
- Stream version where `s` arrives character by character.
