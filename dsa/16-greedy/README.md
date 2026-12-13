---
title: Greedy Algorithms
slug: greedy
order: 16
week: "Week 15"
summary: Build the answer by always making the locally best choice, and prove (usually with an exchange argument) that this never hurts the global optimum.
---

## What & Why

A **greedy algorithm** makes the choice that looks best *right now* and never reconsiders it.
No backtracking, no table of subproblems — just one pass (often after sorting).

**Analogy:** paying ₹87 with Indian/US-style coins, you naturally grab the biggest coin that
fits (50, 20, 10, 5, 2) again and again. For those coin systems this is optimal. For a weird
system like `[1, 3, 4]` and amount 6 it fails (4+1+1 vs 3+3) — which is why greedy needs a
**proof**, not just a gut feeling.

Why learn it:

- When it works, it is the simplest and fastest solution (`O(n)` or `O(n log n)`).
- Interviewers love greedy problems because the code is short but the **reasoning** is the test.
- Many classic algorithms are greedy: Dijkstra, Prim, Kruskal, Huffman coding, activity selection.

## Core Concepts

### The two properties

| Property | Meaning |
|---|---|
| **Greedy-choice property** | Some optimal solution starts with the greedy choice. |
| **Optimal substructure** | After making that choice, the remaining problem is a smaller instance of the same problem. |

DP also needs optimal substructure — the difference is that greedy commits to **one** choice
per step, while DP tries **all** choices.

### Proving a greedy: the exchange argument

1. Take any optimal solution `OPT`.
2. If it doesn't make the greedy choice, **swap** its choice for the greedy one.
3. Show the result is still valid and no worse.
4. Repeat → the greedy solution is optimal.

Example (activity selection — pick most non-overlapping meetings): greedy picks the meeting that
**ends earliest**. If `OPT` starts with a meeting ending later, replace it with the
earliest-ending one: it ends no later, so it can't clash with anything after → still valid, same
count.

### How to spot a greedy problem

- "Maximum number of …", "minimum number of … to cover/remove", with intervals or deadlines.
- Sorting by one key makes the decision obvious.
- You can argue "taking X now never blocks a better option later".
- Small counter-examples **don't** break it (always try 2–3 tiny inputs to test a greedy idea!).

### Greedy vs DP decision

```
Can I prove the local choice is always safe? ──yes──► Greedy
            │
            no / found a counter-example
            ▼
     Overlapping subproblems? ──yes──► DP
            │
            no
            ▼
     Backtracking / brute force
```

## Operations & Complexity

| Pattern | Typical time | Space | Notes |
|---|---|---|---|
| Sort + single scan | O(n log n) | O(1)–O(n) | Intervals, assign cookies, meeting rooms |
| Single scan with running max/min | O(n) | O(1) | Jump game, best time to buy/sell |
| Two pointers after sorting | O(n log n) | O(1) | Boats to save people, assign cookies |
| Priority queue greedy | O(n log n) | O(n) | Task scheduler, Huffman, IPO, meeting rooms II |
| Running balance / reset | O(n) | O(1) | Gas station, Kadane |

## Patterns & Templates

### 1. Interval scheduling (sort by end)

**When:** maximise non-overlapping intervals / minimise removals / min arrows to burst balloons.

```cpp
// returns max number of non-overlapping intervals
int maxNonOverlapping(vector<vector<int>>& iv) {
    sort(iv.begin(), iv.end(), [](auto& a, auto& b) { return a[1] < b[1]; }); // by end
    int count = 0, lastEnd = INT_MIN;
    for (auto& x : iv)
        if (x[0] >= lastEnd) { count++; lastEnd = x[1]; } // fits after the last chosen
    return count;
}
```

**Example:** `[[1,2],[2,3],[3,4],[1,3]]` → sorted by end `[1,2],[2,3],[1,3],[3,4]` → pick
`[1,2],[2,3],[3,4]` → 3 kept, 1 removed.

### 2. Sort both sides + two pointers (matching)

**When:** match "demands" to "resources" (cookies to children, people to boats).

```cpp
int matchCount(vector<int> need, vector<int> have) {
    sort(need.begin(), need.end());
    sort(have.begin(), have.end());
    int i = 0, j = 0;
    while (i < (int)need.size() && j < (int)have.size()) {
        if (have[j] >= need[i]) i++;   // smallest resource that satisfies smallest need
        j++;                           // resource used or too small for anyone
    }
    return i;
}
```

**Example:** need `[1,2,3]`, have `[1,1]` → 1 match.

### 3. Farthest reach (jump / coverage)

**When:** "can you reach the end", "minimum jumps", "minimum taps/videos to cover".

```cpp
bool canReach(vector<int>& a) {
    int far = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        if (i > far) return false;           // stuck before i
        far = max(far, i + a[i]);            // extend coverage
    }
    return true;
}
```

**Example:** `[2,3,1,1,4]` → far: 2, 4, 4, 4, 8 → reachable.

### 4. Running balance with reset

**When:** circular route / prefix that must stay non-negative (gas station, Kadane).

```cpp
int startIndex(vector<int>& gain) {         // gain[i] = gas[i] - cost[i]
    int total = 0, tank = 0, start = 0;
    for (int i = 0; i < (int)gain.size(); i++) {
        total += gain[i]; tank += gain[i];
        if (tank < 0) { start = i + 1; tank = 0; } // nothing in [start..i] can work
    }
    return total < 0 ? -1 : start;
}
```

### 5. Priority-queue greedy

**When:** repeatedly take the current best (largest/smallest) item while the set changes.

```cpp
// Connect ropes with minimum cost: always join the two smallest
long long connectRopes(vector<int>& r) {
    priority_queue<long long, vector<long long>, greater<long long>> pq(r.begin(), r.end());
    long long cost = 0;
    while (pq.size() > 1) {
        long long a = pq.top(); pq.pop();
        long long b = pq.top(); pq.pop();
        cost += a + b; pq.push(a + b);
    }
    return cost;
}
```

**Example:** `[4,3,2,6]` → join 2+3=5, 4+5=9, 6+9=15 → cost 29.

## Common Pitfalls

- **No proof.** Always test the greedy rule on a few tiny cases; if one fails, it's DP.
- **Sorting by the wrong key.** Interval scheduling sorts by **end**, not start or length.
- **Touching intervals.** Decide whether `[1,2]` and `[2,3]` overlap (usually they don't: use `>=`).
- **Comparator bugs.** `sort` comparators must be strict weak orderings (`<`, never `<=`).
- **Overflow** when summing costs — use `long long`.
- **Forgetting a global feasibility check** (e.g. total gas < total cost → -1).
- **Assuming greedy coin change works** for arbitrary denominations.

## Problems in this Topic

- [01 – Assign Cookies](./problems/01-assign-cookies/) — sort both arrays; give each child the smallest cookie that satisfies them.
- [02 – Jump Game](./problems/02-jump-game/) — track the farthest reachable index in one pass.
- [03 – Non-overlapping Intervals](./problems/03-non-overlapping-intervals/) — sort by end; keep earliest-finishing intervals.
- [04 – Gas Station](./problems/04-gas-station/) — running tank; reset the start when it goes negative.

## Checklist

- [ ] I can state the greedy-choice property and optimal substructure.
- [ ] I can write an exchange-argument proof for interval scheduling.
- [ ] I can find a counter-example that shows when greedy fails (coin change `[1,3,4]`).
- [ ] I can choose the right sort key for interval problems.
- [ ] I can solve Jump Game in O(n) with a farthest-reach variable.
- [ ] I can explain why the Gas Station reset trick is correct.
- [ ] I can use a priority queue for "repeatedly pick the best" greedy problems.
- [ ] I can decide between greedy and DP for a new problem.
