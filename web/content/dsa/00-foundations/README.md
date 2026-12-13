---
title: Foundations
slug: foundations
order: 0
week: "Week 1"
summary: Big-O, analysing loops and recursion, the C++ STL toolbox and fast I/O — everything you need before solving your first DSA problem.
---

## What & Why

Before learning *any* data structure you need two things:

1. **A way to measure code** — Big-O notation tells you how the running time (or memory) of your
   program *grows* as the input grows. Interviewers ask "what's the complexity?" after every
   single solution.
2. **A toolbox** — in C++ that toolbox is the **STL** (Standard Template Library). You should never
   hand-write a dynamic array, a hash map or a heap in an interview; you use `vector`,
   `unordered_map` and `priority_queue` and spend your energy on the algorithm.

**Analogy.** Imagine two ways to find a friend's name in a phone book of `n` pages:

- Flip page by page from the start → in the worst case you read all `n` pages → **O(n)**.
- Open in the middle, decide left/right half, repeat → about `log2(n)` flips → **O(log n)**.

For 1,000,000 pages that is 1,000,000 flips vs **20** flips. Big-O captures exactly that difference
without caring whether your computer is fast or slow.

## Core Concepts

### 1. Big-O, Big-Ω, Big-Θ

| Notation | Meaning | Informal reading |
|---|---|---|
| `O(f(n))` | upper bound | "grows **no faster** than f(n)" |
| `Ω(f(n))` | lower bound | "grows **at least** as fast as f(n)" |
| `Θ(f(n))` | tight bound | "grows **exactly** like f(n)" |

In interviews "Big-O" is used loosely to mean the tight worst-case bound. Rules of thumb:

- **Drop constants:** `O(3n + 10)` → `O(n)`.
- **Keep the dominant term:** `O(n² + n log n + n)` → `O(n²)`.
- **Different inputs → different variables:** looping over array `a` (size n) then `b` (size m)
  is `O(n + m)`, not `O(n)`. Nested is `O(n · m)`.

### 2. The growth ladder

```
 time
  ^                                         n!   2^n
  |                                       /    /
  |                                     /    /      n^2
  |                                   /   /      /
  |                                 /  /     /           n log n
  |                              / /    /          ___----
  |                           //   /       ___----            n
  |                        //  /    ___---          ____-----
  |                    /// /___----       ____------
  |               ///__---       ____-----                 log n
  |        __/--___________-----______________________------------
  |___________________________________________________________ 1
  +------------------------------------------------------------> n
```

| Big-O | Name | n = 10⁶ → ops | Typical example |
|---|---|---|---|
| O(1) | constant | 1 | array index, hash lookup (avg) |
| O(log n) | logarithmic | ~20 | binary search |
| O(n) | linear | 10⁶ | single loop |
| O(n log n) | linearithmic | ~2·10⁷ | `sort`, merge sort |
| O(n²) | quadratic | 10¹² ❌ | double loop over pairs |
| O(2ⁿ) | exponential | ∞ ❌ | all subsets |
| O(n!) | factorial | ∞ ❌ | all permutations |

### 3. "Will it pass?" — the 10⁸ rule

A typical judge does roughly **10⁸ simple operations per second**. Use the constraint on `n` to
guess the expected complexity *before* you design anything:

| Max n | Acceptable complexity |
|---|---|
| ≤ 10–12 | O(n!), O(2ⁿ · n) |
| ≤ 20–25 | O(2ⁿ) |
| ≤ 500 | O(n³) |
| ≤ 5 000 | O(n²) |
| ≤ 10⁶ | O(n log n) or O(n) |
| ≤ 10⁹ / 10¹⁸ | O(log n) or O(√n) |

### 4. Space complexity

Space = **extra** memory your algorithm uses (auxiliary space), *including the recursion stack*.
The input itself is usually not counted. A recursive function that goes `n` levels deep uses
`O(n)` stack space even if it allocates nothing.

### 5. Analysing loops

```cpp
for (int i = 0; i < n; i++)          // runs n times             -> O(n)
for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)      // n * n                    -> O(n^2)
for (int i = 0; i < n; i++)
    for (int j = i; j < n; j++)      // n + (n-1) + ... + 1 = n(n+1)/2 -> O(n^2)
for (int i = 1; i < n; i *= 2)       // i = 1,2,4,...,n -> log2 n steps -> O(log n)
for (int i = n; i > 0; i /= 2)       // halves each time         -> O(log n)
for (int i = 0; i * i < n; i++)      // i goes up to sqrt(n)      -> O(sqrt n)
for (int i = 0; i < n; i++)
    for (int j = 1; j < n; j *= 2)   // n * log n                -> O(n log n)
```

**Harmonic trick:** `for i in 1..n: for j = i; j <= n; j += i` does `n/1 + n/2 + ... + n/n ≈ n ln n`
→ **O(n log n)** (this is how the Sieve of Eratosthenes is analysed).

**Amortised analysis:** a `while` loop inside a `for` loop is *not automatically* O(n²). If the inner
pointer only ever moves forward (two pointers, sliding window, monotonic stack), the **total** inner
work across all iterations is O(n), so the whole thing is O(n).

### 6. Analysing recursion

Draw the **recursion tree**: work = (number of nodes) × (work per node).

```
fib(4)                                   level  calls
├── fib(3)                                 0      1
│   ├── fib(2)                             1      2
│   │   ├── fib(1)                         2      4
│   │   └── fib(0)                         3      8   -> ~2^n calls total
│   └── fib(1)
└── fib(2)
    ├── fib(1)
    └── fib(0)
```

| Recurrence | Meaning | Result |
|---|---|---|
| `T(n) = T(n-1) + O(1)` | factorial, linked-list recursion | O(n) |
| `T(n) = T(n-1) + O(n)` | selection sort recursively | O(n²) |
| `T(n) = T(n/2) + O(1)` | binary search | O(log n) |
| `T(n) = 2T(n/2) + O(n)` | merge sort | O(n log n) |
| `T(n) = 2T(n/2) + O(1)` | tree traversal | O(n) |
| `T(n) = 2T(n-1) + O(1)` | naive Fibonacci, subsets | O(2ⁿ) |

**Master theorem (quick form):** for `T(n) = a·T(n/b) + O(n^d)`:
- if `d > log_b a` → `O(n^d)`
- if `d = log_b a` → `O(n^d log n)`
- if `d < log_b a` → `O(n^(log_b a))`

Recursion **space** = maximum depth of the tree (not the number of nodes).

### 7. Memory model refresher

```
 Stack (fast, small ~8MB)            Heap (large, managed by vector/new)
 +----------------------+            +---------------------------------+
 | int x = 5            |            | vector<int> data: [3][1][4][1]  |
 | vector<int> v  ------+----------> |   (contiguous, cache friendly)  |
 |   {ptr, size, cap}   |            +---------------------------------+
 | return address       |
 +----------------------+
```

Huge local arrays like `int a[10000000];` inside a function overflow the stack — use a
`vector` (heap) or a global array instead.

## Operations & Complexity

### Sequence containers

| Operation | Time | Space | Notes |
|---|---|---|---|
| `vector` `push_back` / `pop_back` | O(1) amortised | O(1) | doubles capacity when full |
| `vector` `v[i]` | O(1) | O(1) | no bounds check (use `.at(i)` to check) |
| `vector` `insert`/`erase` at middle | O(n) | O(1) | shifts elements |
| `string` `+=` char | O(1) amortised | O(1) | `s = s + c` is O(n) — avoid in loops! |
| `string` `substr(pos, len)` | O(len) | O(len) | creates a copy |
| `string` `find(t)` | O(n·m) worst | O(1) | fine for small inputs |
| `deque` push/pop front/back | O(1) | O(1) | random access also O(1) |

### Associative containers

| Operation | Time | Space | Notes |
|---|---|---|---|
| `map`/`set` insert, erase, find | O(log n) | O(1) | red-black tree, keys **sorted** |
| `map` `lower_bound(k)` | O(log n) | O(1) | first key ≥ k |
| `unordered_map`/`unordered_set` ops | O(1) avg, O(n) worst | O(1) | hash table, **no order** |
| iterate `map` | O(n) | O(1) | in sorted key order |

### Adaptors

| Operation | Time | Space | Notes |
|---|---|---|---|
| `stack` push / pop / top | O(1) | O(1) | LIFO |
| `queue` push / pop / front | O(1) | O(1) | FIFO |
| `priority_queue` push / pop | O(log n) | O(1) | **max-heap** by default |
| `priority_queue` top | O(1) | O(1) | |

### `<algorithm>`

| Operation | Time | Space | Notes |
|---|---|---|---|
| `sort(b, e)` | O(n log n) | O(log n) | introsort, not stable |
| `stable_sort` | O(n log n) | O(n) | keeps equal elements' order |
| `lower_bound` / `upper_bound` | O(log n) | O(1) | **range must be sorted** |
| `binary_search` | O(log n) | O(1) | returns bool only |
| `reverse`, `accumulate`, `count`, `find` | O(n) | O(1) | |
| `min_element` / `max_element` | O(n) | O(1) | returns an iterator |
| `next_permutation` | O(n) | O(1) | false when wrapped to smallest |
| `unique` | O(n) | O(1) | needs sorted input; use with `erase` |

## Patterns & Templates

### Pattern 1: Competitive / interview C++ skeleton + fast I/O

**When to use:** every standalone program. `cin`/`cout` are synchronised with C's `stdio` by
default, which makes them slow on big inputs (10⁵+ numbers). Two lines fix it.

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false); // unsync C and C++ streams -> much faster cin/cout
    cin.tie(nullptr);            // don't flush cout before every cin
    int n; cin >> n;
    vector<ll> a(n);
    for (auto &x : a) cin >> x;
    cout << accumulate(a.begin(), a.end(), 0LL) << '\n'; // '\n' not endl (endl flushes!)
}
```

**Worked example:** reading 10⁶ integers takes ~0.4 s without these lines and ~0.08 s with them.
After `sync_with_stdio(false)` do **not** mix `scanf/printf` with `cin/cout`.

### Pattern 2: `vector` essentials

```cpp
vector<int> v(5, 0);                 // [0,0,0,0,0]
vector<vector<int>> grid(r, vector<int>(c, -1)); // r x c filled with -1
v.push_back(7); v.pop_back();
v.size(); v.empty(); v.back(); v.front();
sort(v.begin(), v.end());            // ascending
sort(v.rbegin(), v.rend());          // descending
sort(v.begin(), v.end(), [](int a, int b){ return a > b; }); // custom comparator
v.erase(unique(v.begin(), v.end()), v.end()); // dedupe sorted vector
```

**Worked example:** `v = {3,1,3,2}` → `sort` → `{1,2,3,3}` → `unique` moves dups to the end and
returns iterator to `{1,2,3,|3}` → `erase` → `{1,2,3}`.

### Pattern 3: `string` essentials

```cpp
string s = "hello";
s += '!';                 // append char  O(1) amortised
s.substr(1, 3);           // "ell"  (pos, LENGTH) — not (start, end)!
s.find("ll");             // 2, or string::npos if absent
to_string(42); stoi("42"); stoll("123456789012");
for (char c : s) { if (isdigit(c)) {} if (isalpha(c)) {} tolower(c); }
int idx = c - 'a';        // map 'a'..'z' -> 0..25 (frequency arrays!)
```

### Pattern 4: `map` vs `unordered_map`, `set`

```cpp
unordered_map<string,int> freq;     // O(1) avg, unordered
for (auto &w : words) freq[w]++;    // operator[] inserts 0 if missing
if (freq.count("x")) {}             // check existence WITHOUT inserting
map<int,int> m;                     // sorted keys, O(log n)
for (auto &[k, val] : m) {}         // C++17 structured bindings, ascending k
auto it = m.lower_bound(10);        // first key >= 10
set<int> st = {5, 1, 3};            // {1,3,5}
st.insert(2); st.erase(3); *st.begin(); *st.rbegin(); // min, max
```

**Choose `map`** when you need ordering / floor / ceiling queries; **`unordered_map`** otherwise.

### Pattern 5: `stack`, `queue`, `deque`, `priority_queue`

```cpp
stack<int> st;  st.push(1); st.top(); st.pop();
queue<int> q;   q.push(1);  q.front(); q.pop();
deque<int> dq;  dq.push_front(1); dq.push_back(2); dq.pop_front();
priority_queue<int> maxH;                               // largest on top
priority_queue<int, vector<int>, greater<int>> minH;    // smallest on top
priority_queue<pair<int,int>> pq;                       // compares .first, then .second
```

**Worked example:** push 3, 1, 4 into `maxH` → `top()` is 4; into `minH` → `top()` is 1.

### Pattern 6: Binary search helpers on sorted data

```cpp
vector<int> a = {1, 3, 3, 5, 8};
int lb = lower_bound(a.begin(), a.end(), 3) - a.begin(); // 1  (first >= 3)
int ub = upper_bound(a.begin(), a.end(), 3) - a.begin(); // 3  (first >  3)
int cnt = ub - lb;                                        // 2 occurrences of 3
```

```
 index:   0   1   2   3   4
 a    :  [1] [3] [3] [5] [8]
              ^       ^
             lb      ub
```

### Pattern 7: Digit extraction (used by many "foundations" problems)

```cpp
while (n > 0) {
    int d = n % 10;   // last digit
    n /= 10;          // drop last digit
}
```

Runs `⌊log10 n⌋ + 1` times → **O(log n)**.

## Common Pitfalls

- **Integer overflow.** `int` holds up to ~2.1·10⁹. `a * b` with `a, b ≤ 10⁵` overflows — use
  `long long` and write `1LL * a * b`. Sums of 10⁵ values of 10⁹ need `long long`.
- **`v.size() - 1` when `v` is empty** — `size()` is unsigned, so `0 - 1` becomes ~1.8·10¹⁹. Cast:
  `(int)v.size() - 1`.
- **`map[key]` inserts.** Reading `m[k]` to "check" creates a zero entry. Use `count` or `find`.
- **`endl` in loops** flushes every time → TLE. Use `'\n'`.
- **Passing big containers by value** copies them (O(n) per call!). Use `const vector<int>&`.
- **`s = s + c` in a loop** is O(n²); use `s += c` or `push_back`.
- **`unordered_map` worst-case** can be O(n) per op with adversarial inputs; mention it if asked.
- **Forgetting the recursion stack** when stating space complexity.
- **`substr(start, end)` confusion** — the second argument is a *length*.
- **Modifying a container while range-for iterating** it invalidates iterators.

## Problems in this Topic

- [01 – Count Digits](./problems/01-count-digits/) — peel digits with `% 10` and `/ 10`; O(log n).
- [02 – Check Prime](./problems/02-check-prime/) — only test divisors up to √n.
- [03 – GCD (Euclid)](./problems/03-gcd-euclid/) — `gcd(a, b) = gcd(b, a % b)`; O(log min(a,b)).
- [04 – Fibonacci (Recursion)](./problems/04-fibonacci-recursion/) — see how a recursion tree explodes to O(2ⁿ) and how memoisation fixes it.
- [05 – Reverse Integer](./problems/05-reverse-integer/) — build the reversed number, check overflow *before* multiplying.

## Checklist

- [ ] I can state the Big-O of any loop nest, including `i *= 2` and `j = i` style loops.
- [ ] I can draw a recursion tree and derive O(2ⁿ), O(n log n), O(log n) from it.
- [ ] I can use the 10⁸-operations rule to guess the target complexity from constraints.
- [ ] I can explain why the recursion stack counts toward space complexity.
- [ ] I can pick between `vector`, `map`, `unordered_map`, `set`, `stack`, `queue`, `priority_queue`.
- [ ] I can write a min-heap with `priority_queue<int, vector<int>, greater<int>>`.
- [ ] I can use `sort` with a custom comparator and `lower_bound`/`upper_bound` correctly.
- [ ] I know when to use `long long` and how to avoid overflow in `a * b`.
- [ ] I always add `ios::sync_with_stdio(false); cin.tie(nullptr);` for big inputs.
