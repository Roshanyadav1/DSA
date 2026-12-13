---
title: Stack & Queue
slug: stack-queue
order: 4
summary: Build stacks, queues and caches from scratch, then use monotonic stacks, deques and expression parsing to solve "nearest greater/smaller" and window problems in O(n).
---

## Overview

This section first makes you implement the containers yourself, then trains you to spot when LIFO/FIFO
order (or a *monotonic* version of it) turns an O(n²) scan into a single O(n) pass.

- **Container design**: stack or queue on an array, a ring buffer, stack ↔ queue conversions, and amortized analysis.
- **Matching / LIFO**: balanced brackets, postfix evaluation, and infix parsing (Shunting-yard).
- **Monotonic stack**: next/previous greater or smaller, stock span, histogram, rain water, window-size answers.
- **Monotonic deque**: sliding window maximum/minimum.
- **Augmented stacks**: O(1) `getMin`, and O(1) middle via a doubly linked list.
- **Cache design**: LRU (hashmap + linked list), LFU (hashmap + per-frequency lists).
- **Elimination with a stack**: the celebrity problem.

## Problems

| # | Problem | Level | Difficulty | Pattern | Animated |
|---|---|---|---|---|---|
| 91 | [Implement stack using array](./091-implement-stack-using-array/) | Basic | Easy | stack, design | |
| 92 | [Implement queue using array](./092-implement-queue-using-array/) | Basic | Easy | queue, design | |
| 93 | [Implement stack using queues](./093-implement-stack-using-queues/) | Basic | Easy | stack, queue | |
| 94 | [Implement queue using stacks](./094-implement-queue-using-stacks/) | Basic | Easy | amortized-analysis | |
| 95 | [Balanced parentheses](./095-balanced-parentheses/) | Basic | Easy | stack, matching | ▶ |
| 96 | [Next greater element](./096-next-greater-element/) | Basic | Medium | monotonic-stack | ▶ |
| 97 | [Stock span problem](./097-stock-span-problem/) | Basic | Medium | monotonic-stack | ▶ |
| 98 | [Min stack problem](./098-min-stack-problem/) | Intermediate | Medium | stack, design | |
| 99 | [Evaluate postfix expression](./099-evaluate-postfix-expression/) | Intermediate | Medium | expression-parsing | |
| 100 | [Infix to postfix conversion](./100-infix-to-postfix-conversion/) | Intermediate | Medium | expression-parsing | |
| 101 | [Largest rectangle in histogram](./101-largest-rectangle-in-histogram/) | Intermediate | Hard | monotonic-stack | ▶ |
| 102 | [Sliding window maximum using deque](./102-sliding-window-maximum-using-deque/) | Intermediate | Hard | monotonic-deque | |
| 103 | [Circular queue implementation](./103-circular-queue-implementation/) | Intermediate | Medium | circular-buffer | |
| 104 | [LRU Cache with deque + hashmap](./104-lru-cache-with-deque-hashmap/) | Intermediate | Medium | design, hashing | |
| 105 | [Implement LFU Cache](./105-implement-lfu-cache/) | Advanced | Hard | design, hashing | |
| 106 | [Expression evaluation (infix with precedence)](./106-expression-evaluation/) | Advanced | Hard | expression-parsing | |
| 107 | [Trapping rain water (stack method)](./107-trapping-rain-water/) | Advanced | Hard | monotonic-stack | ▶ |
| 108 | [Celebrity problem](./108-celebrity-problem/) | Advanced | Medium | elimination | |
| 109 | [Maximum of minimum for every window size](./109-maximum-of-minimum-for-every-window-size/) | Advanced | Hard | monotonic-stack | |
| 110 | [Design stack with O(1) middle element retrieval](./110-design-stack-with-o-middle-element-retrieval/) | Advanced | Medium | design, linked-list | |

## Study Order & Tips

Suggested order:

1. **Containers:** 91 → 92 → 103 → 93 → 94
2. **LIFO matching and expressions:** 95 → 99 → 100 → 106
3. **Monotonic stack:** 96 → 97 → 101 → 107 → 109
4. **Monotonic deque:** 102
5. **Augmented designs:** 98 → 110 → 108
6. **Caches:** 104 → 105

Tips:

- "Next/previous greater or smaller" (or "how far until something bigger/smaller") almost always means a **monotonic stack**. Pop what can never be an answer again.
- A monotonic stack is O(n) despite the nested `while`, because each element is pushed once and popped at most once. Say this in interviews.
- Store **indices** on the stack/deque when you need distances, widths or window expiry. Store values only when you need nothing else.
- Pop with `<=` vs `<` decides how duplicates behave. Decide deliberately (strictly greater → pop `<=`).
- Operand order on pop: the first pop is the **right** operand (`a - b`, `a / b`).
- Ring buffers: track `count` (or leave one slot empty) to tell full from empty, and wrap every index with `% capacity`.
- O(1) cache design = hashmap for lookup + doubly linked list for order. Store list iterators in the map.
- For any augmented stack (min, middle), cache the extra info per node or derive the pointer move from size parity. Then trace n = 1, 2, 3 by hand.
