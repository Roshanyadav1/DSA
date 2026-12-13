---
title: "Circular queue implementation"
number: 103
slug: 103-circular-queue-implementation
level: Intermediate
difficulty: Medium
patterns: [queue, design, circular-buffer]
link: https://leetcode.com/problems/design-circular-queue/
---

## Problem

Design a fixed-capacity circular queue (ring buffer) of size `k` with:
`enQueue(x)` / `deQueue()` (return `true` on success), `Front()` / `Rear()` (return `-1` if
empty), `isEmpty()` and `isFull()`. Every operation is O(1), and freed slots must be reusable.

## Example

```text
MyCircularQueue(3)
enQueue(1) -> true, enQueue(2) -> true, enQueue(3) -> true
enQueue(4) -> false       (full)
Rear()     -> 3
isFull()   -> true
deQueue()  -> true
enQueue(4) -> true        (reuses the freed slot 0)
Rear()     -> 4
Front()    -> 2
```

## Approach

The linear array queue (#92) wastes slots before `front`. Treat the array as a ring: after the
last index comes index 0. Modulo arithmetic does the wrap. Storing `head` plus a `count` (instead
of `head` and `tail`) removes the classic "is `head == tail` full or empty?" ambiguity.

1. `a[k]`, `head = 0`, `count = 0`.
2. `enQueue(x)`: if full, return false. Otherwise `a[(head + count) % k] = x; count++`.
3. `deQueue()`: if empty, return false. Otherwise `head = (head + 1) % k; count--`.
4. `Front() = a[head]`, `Rear() = a[(head + count - 1) % k]`.
5. `isEmpty`: `count == 0`. `isFull`: `count == k`.

## Dry Run

k = 3

| op | head | count | array slots [0,1,2] | returns |
|---|---|---|---|---|
| enQueue(1) | 0 | 1 | [1, _, _] | true |
| enQueue(2) | 0 | 2 | [1, 2, _] | true |
| enQueue(3) | 0 | 3 | [1, 2, 3] | true |
| enQueue(4) | 0 | 3 | [1, 2, 3] | false |
| deQueue() | 1 | 2 | [_, 2, 3] | true |
| enQueue(4) | 1 | 3 | [4, 2, 3] (slot (1+2)%3 = 0) | true |
| Rear() | 1 | 3 | slot (1+3-1)%3 = 0 | 4 |

## Complexity

- **Time:** O(1) for every operation, which is just index arithmetic.
- **Space:** O(k) for the fixed buffer.

## Edge Cases

- `Front`/`Rear` on an empty queue → `-1`.
- `k = 1`: head and tail are always slot 0.
- Wrap-around happens many times (long runs of enqueue/dequeue).
- `Rear` right after wrap-around: `(head + count - 1) % k`, not `tail - 1`, which could be -1.

## Tips & Tricks

- "Fixed-size buffer, reuse space, FIFO" means a ring buffer with `% capacity`.
- Track `count`, or keep one slot always empty (size `k+1`), to tell full from empty.
- Do not compute `tail - 1` without modulo, because it underflows at index 0.
- Real-world uses: keyboard buffers, network packet queues, producer-consumer, audio streaming.

## Interview Follow-ups

- Circular deque (LeetCode 641): insert and delete at both ends.
- Make it thread-safe (lock-free single-producer/single-consumer ring buffer).
- Overwrite-oldest mode (a logger keeping the last k events).
- Make it growable: copy into a 2× buffer while unrolling the wrap.
