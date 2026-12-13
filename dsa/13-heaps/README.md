---
title: Heaps & Priority Queues
slug: heaps
order: 13
week: "Week 10"
summary: A complete binary tree stored in an array that always gives you the min (or max) in O(1) and updates in O(log n) — the engine behind top-K, k-way merge, running median and Dijkstra.
---

## What & Why

A **heap** is a data structure that answers one question extremely fast: *"what is the smallest
(or largest) item right now?"* — while still allowing fast inserts and removals.

Analogy: a hospital emergency room. Patients don't get treated in arrival order (that would be a
queue); the **most critical** patient is always treated next. New patients can arrive at any time.
That's a **priority queue**, and a heap is how it is implemented.

Where heaps show up:

- **Top-K problems**: k largest / k most frequent / k closest points.
- **K-way merge**: merge k sorted lists/files (external sorting).
- **Running median** / streaming statistics.
- **Graph algorithms**: Dijkstra, Prim's MST, A*.
- **Scheduling**: CPU schedulers, event simulation, task schedulers, timers.

## Core Concepts

### Heap property + shape property

1. **Shape**: a **complete** binary tree — every level full except possibly the last, which is
   filled from left to right.
2. **Order** (min-heap): every parent ≤ its children. So the root is the minimum.
   (Max-heap: every parent ≥ its children.)

Note: a heap is **not** sorted, and there is no left < right rule (unlike a BST).

```text
Min-heap:                     Max-heap:
           1                            9
         /   \                        /   \
        3     2                      7     8
       / \   /                      / \   /
      7   4 5                      3   5 6
```

### Array representation (no pointers needed!)

Because the tree is complete, store it level by level in an array. For index `i` (0-based):

```text
parent(i) = (i - 1) / 2      left(i) = 2*i + 1      right(i) = 2*i + 2

           1(0)
         /      \
       3(1)     2(2)            array: [ 1, 3, 2, 7, 4, 5 ]
      /   \     /                index:  0  1  2  3  4  5
    7(3) 4(4) 5(5)
```

### Sift up (push)

Insert at the end (keeps shape), then swap with parent while smaller than parent.

```text
push(0) into [1,3,2,7,4,5]:
  append  -> [1,3,2,7,4,5,0]   0 at index 6, parent index 2 (value 2)
  0 < 2   -> swap -> [1,3,0,7,4,5,2]   now at index 2, parent index 0 (value 1)
  0 < 1   -> swap -> [0,3,1,7,4,5,2]   at root, stop
```

### Sift down (pop)

Move the last element to the root (keeps shape), then swap with the **smaller child** while larger
than it.

```text
pop() from [0,3,1,7,4,5,2]:
  remove root 0, move last (2) to root -> [2,3,1,7,4,5]
  children of 2 are 3 and 1 -> smaller is 1 -> swap -> [1,3,2,7,4,5]
  2 at index 2: child index 5 (value 5) -> 2 < 5 stop
```

### Heapify (build-heap) is O(n), not O(n log n)

Call sift-down for indices `n/2 - 1` down to `0`. Most nodes are near the bottom and sift down
only a little: the sum is `n/4·1 + n/8·2 + n/16·3 + ... = O(n)`.

### C++ `priority_queue`

```cpp
priority_queue<int> maxHeap;                                  // largest on top (default)
priority_queue<int, vector<int>, greater<int>> minHeap;       // smallest on top
priority_queue<pair<int,int>> pq;                              // compares .first, then .second

// custom comparator: return true if a should be BELOW b (lower priority)
auto cmp = [](const ListNode* a, const ListNode* b) { return a->val > b->val; };  // min-heap
priority_queue<ListNode*, vector<ListNode*>, decltype(cmp)> pq2(cmp);
```

Also available: `make_heap`, `push_heap`, `pop_heap` on a `vector`, and `nth_element` for
one-off k-th queries.

## Operations & Complexity

| Operation | Time | Space | Notes |
|---|---|---|---|
| top / peek (min or max) | O(1) | O(1) | root of the heap |
| push (insert) | O(log n) | O(1) | sift up |
| pop (remove top) | O(log n) | O(1) | sift down |
| build heap from n items | O(n) | O(1) in-place | bottom-up heapify |
| heap sort | O(n log n) | O(1) | not stable |
| search arbitrary value | O(n) | O(1) | heaps don't support search |
| delete / update arbitrary item | O(log n) if index known | | `priority_queue` doesn't support it → lazy deletion or `set` |
| top-K with size-k heap | O(n log k) | O(k) | |
| merge k sorted lists (N total) | O(N log k) | O(k) | |

## Patterns & Templates

### Pattern 1: Top-K with a size-k heap

**When to use:** "k largest", "k most frequent", "k closest". Keep a **min-heap of size k** for the
k *largest* (the root is the smallest of the best k — the one to evict). Use a max-heap for the k
*smallest*.

```cpp
int kthLargest(const vector<int>& nums, int k) {
    priority_queue<int, vector<int>, greater<int>> pq;   // min-heap of the k largest
    for (int x : nums) {
        pq.push(x);
        if ((int)pq.size() > k) pq.pop();                // evict the smallest
    }
    return pq.top();                                     // smallest of the k largest
}
```

Worked example: `[3,2,1,5,6,4]`, `k = 2` → heap ends as `{5, 6}` → answer 5.

### Pattern 2: K-way merge

**When to use:** merge k sorted lists/arrays, smallest range covering k lists, k-th smallest in a
sorted matrix. Heap holds **one candidate per list** (its current head).

```cpp
// (value, list index, element index)
priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>, greater<>> pq;
for (int i = 0; i < k; i++) if (!lists[i].empty()) pq.push({lists[i][0], i, 0});
while (!pq.empty()) {
    auto [v, i, j] = pq.top(); pq.pop();
    out.push_back(v);
    if (j + 1 < (int)lists[i].size()) pq.push({lists[i][j + 1], i, j + 1});
}
```

### Pattern 3: Two heaps (running median / balancing halves)

**When to use:** median of a stream, sliding window median, IPO-style "best affordable item".
Max-heap `lo` holds the smaller half, min-heap `hi` the larger half; keep sizes within 1.

```cpp
priority_queue<int> lo;                                   // max-heap: smaller half
priority_queue<int, vector<int>, greater<int>> hi;        // min-heap: larger half
void add(int x) {
    lo.push(x); hi.push(lo.top()); lo.pop();              // route through lo to keep order
    if (hi.size() > lo.size()) { lo.push(hi.top()); hi.pop(); }   // lo may have 1 extra
}
double median() { return lo.size() > hi.size() ? lo.top() : (lo.top() + hi.top()) / 2.0; }
```

### Pattern 4: Greedy scheduling with a heap

**When to use:** "always process the best available option next" — meeting rooms (min-heap of end
times), task scheduler, reorganize string, connect ropes with minimum cost.

```cpp
// Minimum cost to connect ropes: always merge the two smallest
priority_queue<long long, vector<long long>, greater<long long>> pq(ropes.begin(), ropes.end());
long long cost = 0;
while (pq.size() > 1) {
    long long a = pq.top(); pq.pop();
    long long b = pq.top(); pq.pop();
    cost += a + b; pq.push(a + b);
}
```

### Pattern 5: Implementing a heap by hand

Interviewers sometimes ask for it.

```cpp
struct MinHeap {
    vector<int> a;
    void push(int x) {
        a.push_back(x);
        int i = a.size() - 1;
        while (i > 0 && a[(i - 1) / 2] > a[i]) { swap(a[i], a[(i - 1) / 2]); i = (i - 1) / 2; }
    }
    void pop() {
        a[0] = a.back(); a.pop_back();
        int i = 0, n = a.size();
        while (true) {
            int l = 2 * i + 1, r = l + 1, m = i;
            if (l < n && a[l] < a[m]) m = l;
            if (r < n && a[r] < a[m]) m = r;
            if (m == i) break;
            swap(a[i], a[m]); i = m;
        }
    }
    int top() const { return a[0]; }
};
```

## Common Pitfalls

- **`priority_queue` is a max-heap by default.** For a min-heap use `greater<T>`.
- The comparator is "less-than = lower priority": for a min-heap on custom types write
  `return a->val > b->val;` — it feels backwards at first.
- Calling `top()` / `pop()` on an empty heap → undefined behavior.
- For "k largest" use a **min-heap** of size k (not a max-heap of all n) to get O(n log k).
- Trying to update or erase an arbitrary element in `priority_queue` — not supported. Use **lazy
  deletion** (skip stale entries when popped, as in Dijkstra) or a `std::set`.
- Integer overflow when summing in heap problems (connect ropes) → use `long long`.
- Expecting a heap's array to be sorted — only the root is guaranteed.
- Median with two heaps: computing `(a + b) / 2` with ints truncates — use `/ 2.0`.

## Problems in this Topic

- [01 · Kth Largest Element in an Array](./problems/01-kth-largest-element/) — min-heap of size k; root is the answer.
- [02 · Top K Frequent Elements](./problems/02-top-k-frequent-elements/) — count with a hashmap, keep a size-k heap (or bucket sort).
- [03 · Merge k Sorted Lists](./problems/03-merge-k-sorted-lists/) — min-heap of current list heads.
- [04 · Find Median from Data Stream](./problems/04-find-median-from-data-stream/) — two heaps balancing the halves.

## Checklist

- [ ] I can explain the heap shape + order properties and why the root is the min/max.
- [ ] I can map a heap to an array (parent/child index formulas) and draw both.
- [ ] I can implement push (sift up) and pop (sift down) by hand.
- [ ] I can explain why build-heap is O(n).
- [ ] I can declare min-heaps, max-heaps and custom-comparator heaps in C++ without errors.
- [ ] I can solve top-K problems in O(n log k) and explain the min-heap-for-largest trick.
- [ ] I can merge k sorted lists with a heap and state O(N log k).
- [ ] I can implement the two-heaps running median and keep the halves balanced.
- [ ] I know when to use lazy deletion vs `std::set` for updatable priority queues.
