---
title: Stack & Queue – Practice Set
type: practice
---

## Easy

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Valid Parentheses | Matching stack | https://leetcode.com/problems/valid-parentheses/ | Push openers; on a closer, top must be its partner. |
| 2 | Next Greater Element I | Monotonic stack | https://leetcode.com/problems/next-greater-element-i/ | Precompute NGE for nums2 into a hashmap. |
| 3 | Implement Queue using Stacks | Two stacks | https://leetcode.com/problems/implement-queue-using-stacks/ | Only refill `out` when it is empty. |
| 4 | Implement Stack using Queues | Queue rotation | https://leetcode.com/problems/implement-stack-using-queues/ | After push, rotate the previous n-1 items behind it. |
| 5 | Remove All Adjacent Duplicates In String | Stack as string | https://leetcode.com/problems/remove-all-adjacent-duplicates-in-string/ | Use the answer string itself as a stack. |
| 6 | Baseball Game | Stack simulation | https://leetcode.com/problems/baseball-game/ | Each op only looks at the last 1-2 scores. |
| 7 | Backspace String Compare | Stack / two pointers | https://leetcode.com/problems/backspace-string-compare/ | `#` pops; or scan from the right with skip counters. |

## Medium

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Min Stack | Auxiliary min | https://leetcode.com/problems/min-stack/ | Store (value, minSoFar) pairs. |
| 2 | Daily Temperatures | Monotonic stack (indices) | https://leetcode.com/problems/daily-temperatures/ | Answer = popIndex distance to current index. |
| 3 | Evaluate Reverse Polish Notation | Operand stack | https://leetcode.com/problems/evaluate-reverse-polish-notation/ | Pop b then a; push a op b. |
| 4 | Next Greater Element II | Circular monotonic stack | https://leetcode.com/problems/next-greater-element-ii/ | Iterate 2n times with i % n. |
| 5 | Online Stock Span | Monotonic stack with counts | https://leetcode.com/problems/online-stock-span/ | Store (price, span) and merge popped spans. |
| 6 | Decode String | Two stacks (count, string) | https://leetcode.com/problems/decode-string/ | On `]` pop the count and the prefix string. |
| 7 | Asteroid Collision | Stack simulation | https://leetcode.com/problems/asteroid-collision/ | Only a right-moving top can hit a left-moving new asteroid. |
| 8 | Simplify Path | Stack of directories | https://leetcode.com/problems/simplify-path/ | Split by `/`; `..` pops, `.` and empty are skipped. |

## Hard

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Largest Rectangle in Histogram | Monotonic increasing stack | https://leetcode.com/problems/largest-rectangle-in-histogram/ | When a bar is popped, the current index is its right boundary. |
| 2 | Maximal Rectangle | Histogram per row | https://leetcode.com/problems/maximal-rectangle/ | Build heights row by row and reuse the histogram solution. |
| 3 | Sliding Window Maximum | Monotonic deque | https://leetcode.com/problems/sliding-window-maximum/ | Deque of indices with decreasing values. |
| 4 | Basic Calculator | Sign stack | https://leetcode.com/problems/basic-calculator/ | Push (result, sign) at `(`, pop at `)`. |
| 5 | Trapping Rain Water | Monotonic stack | https://leetcode.com/problems/trapping-rain-water/ | Pop a bottom, water = (min(left, right) - bottom) * width. |
| 6 | Longest Valid Parentheses | Index stack | https://leetcode.com/problems/longest-valid-parentheses/ | Keep the index of the last unmatched `)` at the bottom. |
| 7 | Sum of Subarray Minimums | Prev/next smaller | https://leetcode.com/problems/sum-of-subarray-minimums/ | Contribution of a[i] = a[i] * left * right. |

## Revision Plan

| Day | What to do |
|---|---|
| Day 1 | Solve all Easy problems + Min Stack and Daily Temperatures. Write the monotonic-stack template from memory. |
| Day 3 | Re-solve Daily Temperatures and Next Greater Element II without notes. Attempt Online Stock Span and Decode String. |
| Day 7 | Solve Largest Rectangle in Histogram and Sliding Window Maximum. Explain out loud why each is O(n). |
| Day 21 | Timed mock: one Medium (20 min) + one Hard (35 min) picked at random from this sheet. Re-do any you fail on Day 24. |
