---
title: "Implement queue using array"
number: 92
slug: 092-implement-queue-using-array
level: Basic
difficulty: Easy
patterns: [queue, design]
link: https://www.geeksforgeeks.org/problems/implement-queue-using-array/1
---

## Problem

Implement a FIFO queue of integers on a fixed-size array. Support:

- `enqueue(x)`: add `x` at the back (fail if there is no room)
- `dequeue()`: remove and return the front element (`-1` if empty)
- `peek()`, `size()`, `isEmpty()`

All operations must be O(1). Shifting the array on every dequeue is not allowed.

## Example

```text
capacity = 5
enqueue(1), enqueue(2), enqueue(3)
dequeue()  -> 1
peek()     -> 2
size()     -> 2
dequeue(), dequeue()
isEmpty()  -> true
```

## Approach

A queue works at **two** ends: insert at the back, remove at the front. Brute force would keep the
front at index 0 and shift every element left on dequeue, which is O(n). Instead, keep two
indices and let the front *move*.

1. `front = 0` (first valid element), `rear = 0` (next free slot). Size = `rear - front`.
2. `enqueue(x)`: if `rear == capacity` fail, else `arr[rear++] = x`.
3. `dequeue()`: if `front == rear` it is empty, else `x = arr[front++]`.
4. When the queue becomes empty, reset `front = rear = 0` so the array can be reused.

Limitation: in this linear version the slots before `front` are wasted until the queue empties.
The fix is the **circular queue** (#103), where indices wrap with `% capacity`.

## Dry Run

| op | front | rear | live elements | returns |
|---|---|---|---|---|
| enqueue(1) | 0 | 1 | [1] | true |
| enqueue(2) | 0 | 2 | [1, 2] | true |
| enqueue(3) | 0 | 3 | [1, 2, 3] | true |
| dequeue() | 1 | 3 | [2, 3] | 1 |
| peek() | 1 | 3 | [2, 3] | 2 |
| dequeue() | 2 | 3 | [3] | 2 |
| dequeue() | 0 | 0 | [] (reset) | 3 |

## Complexity

- **Time:** O(1) per operation, since we only move indices and never shift elements.
- **Space:** O(capacity) for the array.

## Edge Cases

- Dequeue or peek on an empty queue.
- Enqueue when `rear == capacity`, even if `front > 0` (the "false full" problem of the linear queue).
- Alternating enqueue/dequeue keeps resetting to 0, so it works fine.

## Tips & Tricks

- FIFO means two indices; LIFO (stack) needs only one.
- `size = rear - front` and `empty <=> front == rear`. Make sure you can derive these yourself.
- Explain the wasted-space flaw unprompted and say a circular buffer fixes it. Interviewers like that.
- Common mistake: shifting elements on dequeue, which turns it into O(n).

## Interview Follow-ups

- Convert it into a circular queue (#103) so no slot is wasted.
- Implement a deque (insert and delete at both ends) on an array.
- Implement a queue with a linked list, or with two stacks (#94).
- Make it thread-safe (a bounded blocking queue with a mutex and condition variables).
