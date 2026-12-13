---
title: "Eulerian path and circuit"
number: 198
slug: 198-eulerian-path-and-circuit
level: Advanced
difficulty: Hard
patterns: [eulerian-path, hierholzer, degree-counting]
link: https://www.geeksforgeeks.org/problems/euler-circuit-and-path/1
---

## Problem

Given an undirected graph with `V` vertices, decide whether it has:

- an **Eulerian circuit**: a closed walk using every edge exactly once (return `2`);
- an **Eulerian path**: an open walk using every edge exactly once (return `1`);
- neither (return `0`).

Then construct the path/circuit with **Hierholzer's algorithm**.

## Example

```text
Input:  V = 3, edges: 0-1, 1-2, 2-0        (triangle)
Output: 2, circuit 0 1 2 0

Input:  V = 4, edges: 0-1, 1-2, 2-0, 0-3   (triangle + tail)
Output: 1, path 0 1 2 0 3       (odd-degree vertices 0 and 3 are the ends)
```

## Approach

Every time a walk passes **through** a vertex it uses 2 of its edges (in and out). So all vertices
need even degree, except the start and end of an open path, which use one unpaired edge each.

Check (undirected):

1. All vertices with degree > 0 must be in **one connected component**, else `0`.
2. Count odd-degree vertices: `0` → circuit (`2`); `2` → path (`1`); otherwise `0`.

Construct (Hierholzer): start at an odd vertex (or any vertex with edges for a circuit). Walk along
unused edges until stuck, pushing vertices on a stack; when the top has no unused edges, pop it into
the answer. Sub-cycles discovered later get spliced in automatically. Reverse at the end.

Brute force: try all edge orderings with backtracking, exponential.

## Dry Run

Example 2 (degrees 0:3, 1:2, 2:2, 3:1 → two odd → path from 0):

| Stack | Action | Path (built backwards) |
|---|---|---|
| [0] | take 0-1 | [] |
| [0,1] | take 1-2 | [] |
| [0,1,2] | take 2-0 | [] |
| [0,1,2,0] | take 0-3 | [] |
| [0,1,2,0,3] | 3 stuck, pop | [3] |
| [0,1,2,0] → [] | all stuck, pop each | [3,0,2,1,0] |

Reversed: `0 1 2 0 3`.

## Complexity

- **Time:** O(V + E), each edge is used once and degree/connectivity checks are linear.
- **Space:** O(V + E), adjacency list, used-edge flags and stack.

## Edge Cases

- No edges at all: trivially a circuit (empty walk).
- Isolated vertices are ignored in the connectivity check.
- Directed graphs use a different rule: `in == out` for all (circuit), or one vertex `out = in + 1` and one `in = out + 1` (path).
- Multi-edges and self-loops: track edges by id so each is used once.

## Tips & Tricks

- "Use every edge exactly once" (vs every **vertex** once = Hamiltonian, which is NP-hard).
- Undirected rule: **0 or 2 odd-degree vertices** + connected.
- Hierholzer: append to the answer on **pop**, then reverse.
- Mark edges used by id; a per-vertex pointer into its adjacency list keeps it linear.

## Interview Follow-ups

- Reconstruct Itinerary (LC 332): directed Eulerian path with lexicographic order.
- Valid Arrangement of Pairs (LC 2097).
- Cracking the Safe (LC 753): Eulerian circuit on a de Bruijn graph.
