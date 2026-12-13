---
title: Daily Temperatures
slug: daily-temperatures
difficulty: Medium
order: 5
patterns: [monotonic-stack, array]
companies: [Amazon, Meta, Google, Microsoft, Uber]
leetcode: https://leetcode.com/problems/daily-temperatures/
---

## Problem

Given an array `temperatures` where `temperatures[i]` is the temperature on day `i`, return an
array `answer` such that `answer[i]` is the **number of days you have to wait** after day `i` to
get a strictly warmer temperature. If no future day is warmer, `answer[i] = 0`.

## Examples

```text
Input:  temperatures = [73,74,75,71,69,72,76,73]
Output: [1,1,4,2,1,1,0,0]
Explanation: Day 2 (75) waits until day 6 (76): 6 - 2 = 4 days.
             Day 6 (76) and day 7 (73) never see anything warmer -> 0.
```

```text
Input:  temperatures = [30,40,50,60]
Output: [1,1,1,0]
```

```text
Input:  temperatures = [30,60,90]
Output: [1,1,0]
```

## Constraints

- `1 <= temperatures.length <= 10^5`
- `30 <= temperatures[i] <= 100`

## Intuition

"How many days until a **warmer** day" = distance to the **next greater element**. This is the
Next Greater Element pattern, but the answer is a *distance*, so the stack must hold **indices**
(you can always look up the value with `temperatures[idx]`).

The stack holds days still waiting for a warmer day; their temperatures are **decreasing** from
bottom to top. When today is warmer than the top, the top's wait is over: `ans[top] = today - top`.

```text
index:  0   1   2   3   4   5   6   7
temp:  73  74  75  71  69  72  76  73
                    \   \  /
                  71 and 69 both resolved by 72 on day 5
```

## Approach 1: Brute Force

For each day `i`, scan `j = i+1 ...` until `temperatures[j] > temperatures[i]`; answer `j - i`.

- **Time O(n^2)** (e.g. a strictly decreasing array). With n = 10^5 this is 10^10 — too slow.
- Space O(1) extra.

## Approach 2: Optimal

1. `ans` = array of `n` zeros; `st` = empty stack of indices.
2. For `i` from `0` to `n-1`:
   1. While `st` is non-empty and `temperatures[i] > temperatures[st.top()]`:
      `j = st.top(); st.pop(); ans[j] = i - j;`
   2. Push `i`.
3. Indices left in the stack keep `ans = 0` (no warmer day).

## Dry Run

`temperatures = [73,74,75,71,69,72,76,73]`

| i | temp | popped (ans set) | stack after (indices → temps) |
|---|---|---|---|
| 0 | 73 | — | [0] → 73 |
| 1 | 74 | 0 (ans[0]=1) | [1] → 74 |
| 2 | 75 | 1 (ans[1]=1) | [2] → 75 |
| 3 | 71 | — | [2,3] → 75,71 |
| 4 | 69 | — | [2,3,4] → 75,71,69 |
| 5 | 72 | 4 (ans[4]=1), 3 (ans[3]=2) | [2,5] → 75,72 |
| 6 | 76 | 5 (ans[5]=1), 2 (ans[2]=4) | [6] → 76 |
| 7 | 73 | — | [6,7] → 76,73 |

Final: `[1,1,4,2,1,1,0,0]` ✔

## Complexity

- **Time: O(n)** — each index is pushed once and popped at most once.
- **Space: O(n)** — the stack (worst case: strictly decreasing temperatures).

## Edge Cases

- Single day → `[0]`.
- Strictly decreasing temps → all zeros; stack grows to n.
- Equal temperatures (`[70,70,70]`) → not *strictly* warmer, so use `>` not `>=`; answer all 0.
- Last day is always 0.

## Follow-ups & Interview Tips

- **O(1) extra space** (besides output): iterate from the right and "jump" using already computed
  answers: `j = i+1; while (t[j] <= t[i]) { if (ans[j]==0) {j = n; break;} j += ans[j]; }`.
  Still amortized O(n) and a great talking point.
- Because temperatures are in `[30,100]`, another solution keeps `next[temp]` = nearest index of
  each temperature seen so far scanning right-to-left: O(n · 70).
- Say explicitly: "I store indices because I need distances."

## Related Problems

- [Next Greater Element I](https://leetcode.com/problems/next-greater-element-i/)
- [Next Greater Element II](https://leetcode.com/problems/next-greater-element-ii/)
- [Online Stock Span](https://leetcode.com/problems/online-stock-span/)
- [Car Fleet](https://leetcode.com/problems/car-fleet/)
- [GFG – Stock Span Problem](https://www.geeksforgeeks.org/problems/stock-span-problem-1587115621/1)
