---
title: Stack & Queue
slug: stack-queue
order: 10
week: "Week 8"
summary: LIFO stacks and FIFO queues, plus the monotonic-stack and deque patterns that turn many O(n^2) scans into O(n).
---

## What & Why

A **stack** is a pile of plates: you can only put a plate on top and take the top plate off.
The last thing you pushed is the first thing you pop — **LIFO** (Last In, First Out).

A **queue** is a line at a ticket counter: people join at the back and are served from the front.
The first one in is the first one out — **FIFO** (First In, First Out).

Why they matter:

- **Stacks** model anything *nested* or *undo-able*: function calls (the call stack), matching
  brackets, browser back button, undo in editors, expression evaluation, DFS.
- **Queues** model anything *processed in arrival order*: print jobs, task schedulers, BFS,
  rate limiters, producer/consumer buffers.
- The **monotonic stack** is one of the highest-yield interview patterns: "next greater / smaller
  element", "daily temperatures", "largest rectangle in histogram", "stock span" are all the same idea.

## Core Concepts

### Stack (LIFO)

```text
push(1) push(2) push(3)          pop() -> 3

   | 3 |  <- top                   | 2 |  <- top
   | 2 |                           | 1 |
   | 1 |                           +---+
   +---+
```

### Queue (FIFO)

```text
push(1) push(2) push(3)          pop() -> 1

 front -> [1][2][3] <- back       front -> [2][3] <- back
```

### Deque (double-ended queue)

Push and pop at **both** ends in O(1). It can act as a stack or a queue, and powers the
"sliding window maximum" monotonic-deque pattern.

```text
 push_front / pop_front  <->  [a][b][c][d]  <->  push_back / pop_back
```

### C++ STL cheat sheet

| Container | Header | Key methods | Notes |
|---|---|---|---|
| `stack<T>` | `<stack>` | `push`, `pop`, `top`, `empty`, `size` | `pop()` returns `void` — read `top()` first |
| `queue<T>` | `<queue>` | `push`, `pop`, `front`, `back`, `empty` | adapter over `deque` by default |
| `deque<T>` | `<deque>` | `push_front/back`, `pop_front/back`, `front`, `back`, `[]` | random access too |
| `priority_queue<T>` | `<queue>` | `push`, `pop`, `top` | a heap, not a FIFO queue (see Heaps topic) |

> A `vector<T>` with `push_back` / `pop_back` / `back()` is also a perfectly good stack and is
> often faster and easier to debug (you can print it).

### How they are implemented under the hood

- **Array-based stack**: keep an array and an index `top`. Push writes at `top++`, pop does `--top`.
- **Linked-list stack**: push = insert at head, pop = remove head.
- **Circular-array queue**: two indices `head` and `tail` that wrap around with `% capacity`.

```text
Circular queue, capacity 5, after push 1..4 and pop twice:

 index:   0   1   2   3   4
        [ . | . | 3 | 4 | . ]
                  ^       ^
                head     tail   (next write)
```

### Monotonic stack

A stack whose contents are kept **sorted** (increasing or decreasing) from bottom to top. Before
pushing `x`, we pop every element that would break the order. Each popped element has just met
its "answer" (e.g., its next greater element is `x`). Every element is pushed once and popped at
most once, so the whole scan is **O(n)**.

```text
Next greater element for [2, 1, 5]   (stack keeps a DECREASING sequence)

i=0 x=2: stack []      -> push 2           stack [2]
i=1 x=1: 1 < 2         -> push 1           stack [2,1]
i=2 x=5: 5 > 1 pop 1 (NGE[1]=5)
         5 > 2 pop 2 (NGE[0]=5) -> push 5  stack [5]
end:     5 has no NGE -> -1
```

## Operations & Complexity

| Operation | Time | Space | Notes |
|---|---|---|---|
| stack push / pop / top | O(1) | O(1) | amortized O(1) for vector-backed |
| queue push / pop / front | O(1) | O(1) | `std::queue` uses `deque` internally |
| deque push/pop at either end | O(1) | O(1) | |
| search for a value | O(n) | O(1) | stacks/queues are not for searching |
| monotonic stack over n items | O(n) total | O(n) | each item pushed & popped at most once |
| queue via two stacks (pop) | O(1) amortized | O(n) | worst case O(n) for a single pop |
| min-stack getMin | O(1) | O(n) | store (value, minSoFar) pairs |

## Patterns & Templates

### Pattern 1: Matching / nesting with a stack

**When to use:** brackets, tags, "remove adjacent duplicates", decoding `3[a2[c]]`, simplifying
paths `/a/./b/../c`. The clue: *the most recent unmatched thing must be closed first*.

```cpp
bool isBalanced(const string& s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') st.push(c);   // opener: remember it
        else {
            if (st.empty()) return false;                   // closer with nothing open
            char o = st.top(); st.pop();
            if ((c == ')' && o != '(') || (c == ']' && o != '[') || (c == '}' && o != '{'))
                return false;                               // wrong type of closer
        }
    }
    return st.empty();                                      // leftovers => unbalanced
}
```

Worked example: `"{[]}"` → push `{`, push `[`, `]` matches `[`, `}` matches `{`, stack empty → `true`.

### Pattern 2: Monotonic stack (next greater / smaller)

**When to use:** "for each element find the nearest element to the left/right that is
greater/smaller", "how many days until warmer", "span", "largest rectangle".

```cpp
// nge[i] = next element to the right strictly greater than a[i], or -1
vector<int> nextGreater(const vector<int>& a) {
    int n = a.size();
    vector<int> nge(n, -1);
    stack<int> st;                        // stores INDICES, values decreasing bottom->top
    for (int i = 0; i < n; i++) {
        while (!st.empty() && a[st.top()] < a[i]) {
            nge[st.top()] = a[i];         // a[i] is the answer for the popped index
            st.pop();
        }
        st.push(i);
    }
    return nge;
}
```

Variations — just flip the comparison or the direction:

| Want | Iterate | Pop while |
|---|---|---|
| next greater (right) | left → right | `a[top] < a[i]` |
| next smaller (right) | left → right | `a[top] > a[i]` |
| previous greater (left) | left → right, answer = top *after* popping | `a[top] <= a[i]` |
| previous smaller (left) | left → right, answer = top after popping | `a[top] >= a[i]` |

Worked example: `[4, 5, 2, 25]` → `[5, 25, 25, -1]`.

### Pattern 3: Auxiliary stack for O(1) extra queries (Min Stack)

**When to use:** "design a stack that also supports getMin/getMax in O(1)".
Store alongside each value the min of everything at or below it.

```cpp
stack<pair<int,int>> st;                  // (value, min so far)
void push(int x) { int m = st.empty() ? x : min(x, st.top().second); st.push({x, m}); }
int  getMin()    { return st.top().second; }
```

### Pattern 4: Queue for level-by-level / BFS processing

**When to use:** shortest path in unweighted graphs, level order traversal, "rotting oranges",
multi-source spreading.

```cpp
queue<int> q; q.push(start); visited[start] = true;
while (!q.empty()) {
    int sz = q.size();                    // everything currently in q = one level
    while (sz--) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) if (!visited[v]) { visited[v] = true; q.push(v); }
    }
}
```

### Pattern 5: Monotonic deque (sliding window max/min)

**When to use:** max/min of every window of size k in O(n).

```cpp
deque<int> dq;                            // indices, values decreasing front->back
for (int i = 0; i < n; i++) {
    if (!dq.empty() && dq.front() <= i - k) dq.pop_front();       // out of window
    while (!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back();    // useless smaller items
    dq.push_back(i);
    if (i >= k - 1) ans.push_back(a[dq.front()]);                  // front = window max
}
```

### Pattern 6: Simulating one structure with another

Queue from two stacks (amortized O(1)), stack from one/two queues (O(n) push or pop). The trick
for queue-via-stacks: only pour `in` into `out` when `out` is empty.

## Common Pitfalls

- Calling `st.top()` or `q.front()` on an **empty** container → undefined behavior (often a crash).
  Always check `empty()` first.
- `stack::pop()` returns `void`. Write `int x = st.top(); st.pop();`, not `int x = st.pop();`.
- In monotonic stacks, **store indices, not values**, when you need distances (Daily Temperatures)
  or need to write answers back into an array.
- Strict vs non-strict comparison (`<` vs `<=`) matters with **duplicates** — decide whether equal
  elements should pop each other.
- Forgetting the elements left in the stack at the end — they have "no answer" (usually -1 or 0).
- For circular arrays (Next Greater Element II), loop `2n` times and use `i % n`.
- Don't confuse `priority_queue` with `queue`: it pops the *largest* element, not the oldest.
- `queue` has no iterator / no `[]`; use `deque` if you need to peek at arbitrary positions.

## Problems in this Topic

- [01 · Valid Parentheses](./problems/01-valid-parentheses/) — push openers, pop & match on closers.
- [02 · Next Greater Element](./problems/02-next-greater-element/) — decreasing monotonic stack + hashmap.
- [05 · Implement Queue using Stacks](./problems/03-implement-queue-using-stacks/) — `in` and `out` stacks, lazy transfer.
- [03 · Min Stack](./problems/04-min-stack/) — store the running minimum with each element.
- [04 · Daily Temperatures](./problems/05-daily-temperatures/) — monotonic stack of indices; answer is an index difference.

## Checklist

- [ ] I can explain LIFO vs FIFO with a real-world example and name 3 uses of each.
- [ ] I can use `stack`, `queue`, `deque` in C++ without looking up method names.
- [ ] I can implement a stack and a circular queue using a plain array.
- [ ] I can solve bracket matching and explain why a stack is the right tool.
- [ ] I can write the monotonic stack template for next greater / smaller (left & right) from memory.
- [ ] I can prove the monotonic stack is O(n) using the "each element pushed/popped once" argument.
- [ ] I can design a Min Stack with O(1) getMin.
- [ ] I can build a queue from two stacks and explain amortized O(1).
- [ ] I can solve sliding window maximum with a monotonic deque.
