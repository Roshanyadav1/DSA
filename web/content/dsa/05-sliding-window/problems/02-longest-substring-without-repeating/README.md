---
title: Longest Substring Without Repeating Characters
slug: longest-substring-without-repeating
difficulty: Medium
order: 2
patterns: [sliding-window, hashing, string]
companies: [Amazon, Google, Microsoft, Meta, Bloomberg, Adobe]
leetcode: https://leetcode.com/problems/longest-substring-without-repeating-characters/
visualizer: longest-substring-no-repeat
---

## Problem

Given a string `s`, return the length of the **longest substring** (contiguous!) that contains
**no repeated characters**.

## Examples

```text
Input:  s = "abcabcbb"
Output: 3
Explanation: "abc" is the longest substring with all distinct characters.
```

```text
Input:  s = "bbbbb"
Output: 1
Explanation: every substring longer than 1 repeats 'b'.
```

```text
Input:  s = "pwwkew"
Output: 3
Explanation: "wke". Note "pwke" is a subsequence, not a substring.
```

## Constraints

- `0 <= s.length <= 5 * 10^4`
- `s` consists of English letters, digits, symbols and spaces (ASCII).

## Intuition

"Longest **substring** such that <condition>" → **variable sliding window**.
The condition "no repeated characters" is monotonic: if a window has a duplicate, any larger
window containing it also has that duplicate. So when a duplicate appears, we only ever need to
move `left` **forward** — never back.

Even better: if we remember the **last index** where each character appeared, we can jump `left`
straight past the previous occurrence instead of stepping one at a time.

```text
s = a b c a b c b b
    0 1 2 3 4 5 6 7
          ^ right=3 sees 'a', last seen at 0 → left jumps to 1
```

## Approach 1: Brute Force

Try every start `i`; extend `j` while characters stay unique (use a set); record the max length.

- Time: **O(n²)** (O(n³) if you re-check uniqueness each time).
- Space: **O(min(n, Σ))** for the set.

## Approach 2: Optimal

Sliding window with a **last-seen index** array (`lastSeen[256]`, initialised to −1):

1. `left = 0`, `best = 0`.
2. For each `right` from `0` to `n−1`, let `c = s[right]`:
   1. If `lastSeen[c] >= left`, `c` is already inside the window → move `left = lastSeen[c] + 1`.
   2. Update `lastSeen[c] = right`.
   3. `best = max(best, right − left + 1)`.
3. Return `best`.

The `>= left` check matters: an old occurrence *before* the window must be ignored (otherwise
`left` could move backwards — see "abba").

## Dry Run

`s = "abcabcbb"`

| right | char | lastSeen[char] before | inside window? | left | window | best |
|---|---|---|---|---|---|---|
| 0 | a | -1 | no | 0 | a | 1 |
| 1 | b | -1 | no | 0 | ab | 2 |
| 2 | c | -1 | no | 0 | abc | 3 |
| 3 | a | 0 | yes (0 ≥ 0) | 1 | bca | 3 |
| 4 | b | 1 | yes | 2 | cab | 3 |
| 5 | c | 2 | yes | 3 | abc | 3 |
| 6 | b | 4 | yes | 5 | cb | 3 |
| 7 | b | 6 | yes | 7 | b | 3 |

Answer: **3**.

## Complexity

- **Time: O(n)** — one pass; `left` only jumps forward.
- **Space: O(Σ)** = O(256) for the last-seen table (constant).

## Edge Cases

- Empty string → 0.
- All same characters → 1.
- All distinct → n.
- `"abba"` → when the second `a` comes, its last index (0) is **before** `left` (2), so ignore it. Answer 2.
- Spaces and symbols are characters too; use a 256-size table and `unsigned char`.

## Follow-ups & Interview Tips

- Mention both versions: the frequency-count shrink loop (`while (cnt[c] > 1)`) and the
  last-seen jump. Both are O(n); the jump does fewer steps.
- *Return the substring?* Store `bestStart` when `best` improves.
- *At most k distinct characters?* Same window, but track number of distinct chars via counts.
- *Unicode?* Use `unordered_map<char32_t,int>`.

## Related Problems

- [Longest Repeating Character Replacement](https://leetcode.com/problems/longest-repeating-character-replacement/)
- [Longest Substring with At Most K Distinct Characters](https://leetcode.com/problems/longest-substring-with-at-most-k-distinct-characters/)
- [Minimum Window Substring](https://leetcode.com/problems/minimum-window-substring/)
- [Permutation in String](../04-permutation-in-string/)
