---
title: Stack & Queue – Tips & Tricks
type: tips
---

## Tips & Tricks

1. **Matching / nesting → stack.** Parentheses, undo, nested structures, expression evaluation.
2. **Next greater / smaller → monotonic stack.** Store **indices**. Pop while the current value breaks the monotonic order. Each pop gives one answer.
3. **Daily temperatures.** The answer is `i - st.top()` when you pop, and it's O(n) amortized.
4. **Min stack.** Store `(value, minSoFar)` pairs, or keep a second stack of minimums.
5. **Queue from two stacks.** Push to `in`. On pop, if `out` is empty, move everything from `in` to `out`. That's amortized O(1).
6. **BFS = queue.** Whenever you need "level by level" or the fewest steps, use a queue.
7. **Pitfall.** `st.top()` or `q.front()` on an empty container is undefined behaviour. Always check `empty()` first.

> 💡 See also: [General problem-solving tips](../../guides/TIPS_AND_TRICKS.md)
