---
title: Recursion & Backtracking
slug: recursion-backtracking
order: 8
week: "Week 7"
summary: Solve problems by reducing them to smaller copies of themselves, and systematically explore all choices with the choose / explore / un-choose backtracking template.
---

## What & Why

**Recursion** is when a function solves a problem by calling itself on a **smaller** version of the
same problem, until it reaches a version so small that the answer is obvious (the **base case**).

**Backtracking** is recursion used to **explore a space of choices**: make a choice, recursively
explore everything that follows from it, then **undo** the choice and try the next one. It's how you
generate all subsets, permutations, combinations, solve N-Queens, Sudoku, or search a word in a grid.

**Real-world analogy (recursion):** Russian nesting dolls — to count dolls, open one and count the
dolls inside it (same problem, smaller), until you reach the solid smallest doll (base case).

**Real-world analogy (backtracking):** walking through a maze. At each junction pick a path; if you
hit a dead end, walk **back** to the last junction and try a different path.

## Core Concepts

### 1. The two ingredients of every recursive function

```cpp
int factorial(int n) {
    if (n <= 1) return 1;            // BASE CASE: stop. Without it → infinite recursion → stack overflow
    return n * factorial(n - 1);     // RECURSIVE CASE: trust the smaller call, combine its result
}
```

- **Base case** — the smallest input you can answer directly. Every path must eventually reach one.
- **Recursive case** — express the answer using answers to *smaller* inputs (progress toward the base case).
- **Leap of faith** — while writing the recursive case, *assume* the recursive call already works for
  the smaller input. Don't trace it in your head; just make sure the base case and the reduction are right.

### 2. The call stack

Each call gets its own **stack frame** (parameters, local variables, return address). Frames are
pushed when a call starts and popped when it returns.

```text
factorial(4)                          call stack (top = current)
 └─ 4 * factorial(3)                   ┌──────────────┐
         └─ 3 * factorial(2)           │ factorial(1) │ ← base case, returns 1
                 └─ 2 * factorial(1)   │ factorial(2) │   waits for 1  → returns 2
                         └─ 1          │ factorial(3) │   waits for 2  → returns 6
                                       │ factorial(4) │   waits for 6  → returns 24
                                       └──────────────┘
```

- Depth of recursion = maximum number of frames alive at once = **extra space** used, O(depth).
- Typical default stack is ~1–8 MB → roughly 10⁴–10⁵ frames. Recursion depth of 10⁶ will crash
  (**stack overflow**); convert to iteration or use an explicit stack.

### 3. The recursion tree

When a function makes **more than one** recursive call, the calls form a tree. Drawing it is the
best way to understand time complexity.

```text
fib(4)
├── fib(3)
│   ├── fib(2)
│   │   ├── fib(1)  = 1
│   │   └── fib(0)  = 0
│   └── fib(1)      = 1
└── fib(2)                 ← computed AGAIN (overlapping subproblem → memoize → DP)
    ├── fib(1)      = 1
    └── fib(0)      = 0
```

- **Time ≈ (number of nodes) × (work per node).** fib has ~2ⁿ nodes → O(2ⁿ).
- **Space ≈ height of the tree** (only one root-to-leaf path is on the stack at a time) → O(n).
- Repeated subtrees mean you should **memoize** (that's dynamic programming).

### 4. Backtracking = DFS over a decision tree

Each level of the tree is a **decision**; each edge is a **choice**; each leaf is a complete candidate.

```text
Subsets of [1,2,3]: at each level decide "take" or "skip" the element.

                         []
               take 1 /       \ skip 1
                   [1]           []
           take 2 /   \       /     \
              [1,2]   [1]    [2]     []
             /   \    / \    / \    /  \
       [1,2,3][1,2][1,3][1][2,3][2][3] []     ← 8 leaves = 2³ subsets
```

### 5. The choose / explore / un-choose template

```cpp
void backtrack(State& state, Choices& choices) {
    if (isComplete(state)) {          // base case: a full candidate
        record(state);
        return;
    }
    for (auto& c : choices) {
        if (!isValid(state, c)) continue;   // PRUNE: skip choices that can't lead to a solution
        choose(state, c);                   // 1. CHOOSE   – modify state  (path.push_back(c))
        backtrack(state, choices);          // 2. EXPLORE  – recurse with the new state
        unchoose(state, c);                 // 3. UN-CHOOSE – undo exactly what you did (path.pop_back())
    }
}
```

Why un-choose? We share **one** `path` (and `used[]`, board, etc.) across the whole search, so after
exploring a branch we must restore the state before trying a sibling branch. Forgetting this is the
#1 backtracking bug.

**Pruning** is what makes backtracking practical: cut a branch as soon as it can't produce a valid
answer (sum already exceeds target, queen attacked, letter doesn't match).

## Operations & Complexity

| Problem shape | Time | Space (stack + path) | Notes |
|---|---|---|---|
| Linear recursion (factorial, sum of list) | O(n) | O(n) | one call per level |
| Binary search / halving recursion | O(log n) | O(log n) | |
| Two calls per level without memo (naïve fib) | O(2ⁿ) | O(n) | exponential tree |
| Subsets (2 choices × n levels) | O(n · 2ⁿ) | O(n) | 2ⁿ subsets, O(n) to copy each |
| Permutations | O(n · n!) | O(n) | n! leaves |
| Combinations C(n, k) | O(k · C(n,k)) | O(k) | |
| N-Queens | O(n!) (heavily pruned) | O(n) | one queen per row |
| Grid word search | O(m·n · 3ᴸ) | O(L) | L = word length; 3 directions after the first step |
| Recursion with memoization | O(#states × work per state) | O(#states) | becomes DP |

## Patterns & Templates

### Pattern 1: Plain recursion (reduce and combine)

**When to use:** the answer for `n` is built from the answer for a smaller input (factorial, power,
reverse a list, tree height).

```cpp
long long power(long long x, int n) {          // fast exponentiation
    if (n == 0) return 1;                       // base case
    long long half = power(x, n / 2);           // trust the smaller call
    return (n % 2 == 0) ? half * half : half * half * x;
}
```

**Worked example:** `power(2, 10)` → `power(2,5)` → `power(2,2)` → `power(2,1)` → `power(2,0)=1`;
back up: 2, 4, 32, 1024. Only 5 calls (O(log n)).

### Pattern 2: Take / skip (subsets, include-exclude)

**When to use:** every element is either in or out — subsets, subset sum, "target sum" style questions.

```cpp
void dfs(int i, vector<int>& nums, vector<int>& path, vector<vector<int>>& out) {
    if (i == (int)nums.size()) { out.push_back(path); return; }
    path.push_back(nums[i]);  dfs(i + 1, nums, path, out);  path.pop_back();  // take
    dfs(i + 1, nums, path, out);                                              // skip
}
```

**Worked example:** `[1,2]` → `[1,2], [1], [2], []`.

### Pattern 3: Loop over remaining choices with a start index (combinations)

**When to use:** combinations / combination sum — order doesn't matter, so only pick elements at or
after `start` to avoid duplicates like `[2,3]` and `[3,2]`.

```cpp
void dfs(int start, int remain, vector<int>& c, vector<int>& path, vector<vector<int>>& out) {
    if (remain == 0) { out.push_back(path); return; }
    for (int i = start; i < (int)c.size() && c[i] <= remain; i++) {   // c sorted → prune
        path.push_back(c[i]);
        dfs(i, remain - c[i], c, path, out);   // i (not i+1) → element can be reused
        path.pop_back();
    }
}
```

**Worked example:** `c = [2,3,6,7]`, target 7 → `[2,2,3]`, `[7]`.

### Pattern 4: Permutations with a `used[]` array

**When to use:** order matters; every element used exactly once.

```cpp
void dfs(vector<int>& nums, vector<bool>& used, vector<int>& path, vector<vector<int>>& out) {
    if (path.size() == nums.size()) { out.push_back(path); return; }
    for (int i = 0; i < (int)nums.size(); i++) {
        if (used[i]) continue;
        used[i] = true;  path.push_back(nums[i]);     // choose
        dfs(nums, used, path, out);                   // explore
        path.pop_back(); used[i] = false;             // un-choose
    }
}
```

**Worked example:** `[1,2,3]` → 6 permutations starting `[1,2,3], [1,3,2], [2,1,3], …`.

### Pattern 5: Constraint placement / grid search

**When to use:** place items under constraints (N-Queens, Sudoku) or search paths in a grid
(Word Search). Check validity **before** recursing; mark/unmark cells.

```cpp
bool dfs(grid, r, c, k) {
    if (k == word.size()) return true;
    if (out of bounds || grid[r][c] != word[k]) return false;
    char saved = grid[r][c]; grid[r][c] = '#';           // choose (mark visited)
    bool found = dfs(r+1,c,k+1) || dfs(r-1,c,k+1) || dfs(r,c+1,k+1) || dfs(r,c-1,k+1);
    grid[r][c] = saved;                                   // un-choose (unmark)
    return found;
}
```

## Common Pitfalls

- **Missing or wrong base case** → infinite recursion / stack overflow.
- **Not making progress** toward the base case (e.g., calling `f(n)` from `f(n)`).
- **Forgetting to un-choose** (no `pop_back()`, not resetting `used[i]` or the board cell).
- **Storing a reference instead of a copy**: `out.push_back(path)` copies — good; storing a pointer to
  `path` would show the final (empty) state.
- **Passing big containers by value** at each call → hidden O(n) copies. Pass by reference and undo.
- **Duplicate answers** when the input has duplicates — sort first and skip `nums[i] == nums[i-1]` at the
  same tree level.
- **No pruning** → TLE. Sort candidates and `break` when they exceed the remaining target.
- **Deep recursion on large inputs** (linked list of 10⁵ nodes) → use iteration.

## Problems in this Topic

- [Subsets](./problems/01-subsets/) – take/skip each element; 2ⁿ leaves in the decision tree.
- [Permutations](./problems/02-permutations/) – choose any unused element at each level (`used[]`).
- [Combination Sum](./problems/03-combination-sum/) – start index + reuse allowed + prune when candidate > remaining.
- [Word Search](./problems/04-word-search/) – grid DFS; mark cell visited, recurse 4 ways, unmark.
- [N-Queens](./problems/05-n-queens/) – one queen per row; columns and diagonals tracked in O(1) sets.

## Checklist

- [ ] I can identify the base case and recursive case of any recursive function.
- [ ] I can draw the call stack for a simple recursion and explain stack overflow.
- [ ] I can draw a recursion tree and use it to estimate time (nodes × work) and space (height).
- [ ] I can write the choose / explore / un-choose template from memory.
- [ ] I can generate subsets, permutations and combinations and state their complexities.
- [ ] I know how to avoid duplicate results (sort + skip same value at the same level).
- [ ] I can add pruning to cut useless branches early.
- [ ] I can tell when recursion has overlapping subproblems and should be memoized (DP).
