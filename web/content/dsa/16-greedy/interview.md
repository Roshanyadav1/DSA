---
title: Greedy Algorithms – Interview Questions
type: interview
---

## Conceptual Questions

### Q1. What is a greedy algorithm?

An algorithm that builds a solution step by step, always choosing the option that looks best at
that moment, and never revisiting a decision. It is correct only when the problem has the
**greedy-choice property** (a locally optimal choice is part of some globally optimal solution)
and **optimal substructure**.

### Q2. How do you prove a greedy algorithm is correct?

Most commonly with an **exchange argument**: take any optimal solution, swap its first
differing choice for the greedy choice, and show it stays feasible and no worse. Alternatives:
**greedy stays ahead** (after each step the greedy solution is at least as good as any other)
or a structural bound (show no solution can beat a certain value, and greedy achieves it).

### Q3. Greedy vs dynamic programming — what's the difference?

Both need optimal substructure. Greedy commits to **one** choice per step (fast, no table). DP
evaluates **all** choices and stores subproblem answers. If you can find a counter-example to
the greedy rule, you need DP.

### Q4. Give an example where greedy fails.

Coin change with coins `[1, 3, 4]` and amount 6: greedy picks 4+1+1 (3 coins), optimal is 3+3
(2 coins). Also 0/1 knapsack by value/weight ratio: `W=4, wt=[3,2,2], val=[5,3,3]` — greedy 5,
optimal 6.

### Q5. Why sort by end time in interval scheduling, not start time or length?

Ending earliest leaves the most room for the remaining intervals. Sorting by start fails:
`[1,10],[2,3],[4,5]` — start-first picks `[1,10]` and gets 1. Sorting by length fails:
`[1,5],[4,7],[6,10]` — shortest `[4,7]` blocks both others (1 vs 2).

### Q6. Fractional knapsack vs 0/1 knapsack?

Fractional allows taking part of an item → greedy by `value/weight` is optimal (fill with the
best ratio first). 0/1 does not → greedy fails, use DP `O(n·W)`.

### Q7. Which famous algorithms are greedy?

Dijkstra (always expand the closest unvisited node), Prim and Kruskal (cheapest safe edge),
Huffman coding (merge two least-frequent nodes), activity selection, and Kadane's algorithm can
be viewed as greedy (drop a negative prefix).

### Q8. What's the typical time complexity of greedy solutions?

Dominated by sorting: `O(n log n)`. Scan-only greedies are `O(n)`. Heap-based greedies are
`O(n log n)` or `O(k log n)`.

### Q9. In Jump Game, why is tracking only the farthest index enough?

Reachable indices always form a prefix `[0, far]`: if you can reach index `j`, you can reach
every index before it (you passed through them or jumped over from a reachable spot with a
larger range). So a single number `far` describes the whole reachable set.

### Q10. In Gas Station, why can we skip directly to `i + 1` when the tank goes negative?

If starting from `s` you fail at `i`, then every station `k` in `(s, i]` also fails at or before
`i`: you arrived at `k` with tank ≥ 0, so starting fresh at `k` with tank 0 is no better. So no
start in `[s, i]` works, and the next candidate is `i + 1`.

## Coding Questions Asked Frequently

| Problem | Companies | Key idea |
|---|---|---|
| Jump Game / II | Amazon, Microsoft, Google | Farthest reach; BFS levels for min jumps |
| Gas Station | Amazon, Google, Bloomberg | Total ≥ 0 ⇒ answer exists; reset start on negative tank |
| Non-overlapping Intervals | Meta, Amazon, Google | Sort by end, count kept |
| Task Scheduler | Meta, Amazon, Microsoft | Most frequent task dictates idle slots |
| Partition Labels | Amazon, Meta | Last occurrence of each char |
| Candy | Amazon, Google, Microsoft | Two passes |
| Meeting Rooms II | Google, Meta, Amazon | Sort starts/ends or min-heap of end times |
| Assign Cookies | Amazon, Adobe | Sort both, two pointers |

## How to Talk Through It

1. **State the greedy rule clearly**: "I'll sort by end time and always take the next interval
   that starts after the last chosen end."
2. **Test it on a tiny tricky input out loud** before coding — show you considered failure.
3. **Give a one-paragraph proof**, usually exchange argument. Even an informal one scores well.
4. **Mention the alternative**: "If greedy didn't hold I'd use DP, O(n²)/O(n·W)."
5. **Complexity**: sorting dominates → `O(n log n)`; mention extra space (often `O(1)`).
6. **Edge cases**: empty input, all overlapping, touching boundaries, negative totals.
