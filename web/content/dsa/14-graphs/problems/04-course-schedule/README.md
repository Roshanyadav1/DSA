---
title: Course Schedule
slug: course-schedule
difficulty: Medium
order: 4
patterns: [graph, topological-sort, bfs, cycle-detection]
companies: [Amazon, Meta, Google, Microsoft, Uber]
leetcode: https://leetcode.com/problems/course-schedule/
visualizer: topological-sort
---

## Problem

There are `numCourses` courses labelled `0..numCourses-1`. `prerequisites[i] = [a, b]` means you
must take course `b` **before** course `a`. Return `true` if it is possible to finish all courses,
otherwise `false`.

## Examples

```text
Input:  numCourses = 2, prerequisites = [[1,0]]
Output: true
Explanation: take 0, then 1.     0 ---> 1
```

```text
Input:  numCourses = 2, prerequisites = [[1,0],[0,1]]
Output: false
Explanation: 0 needs 1 and 1 needs 0 -> a cycle, impossible.

        0 ---> 1
        ^      |
        +------+
```

```text
Input:  numCourses = 4, prerequisites = [[1,0],[2,0],[3,1],[3,2]]
Output: true

        0 ---> 1 ---> 3
        |             ^
        +----> 2 -----+       one valid order: 0, 1, 2, 3
```

## Constraints

- `1 <= numCourses <= 2000`
- `0 <= prerequisites.length <= 5000`
- All pairs `[a, b]` are distinct.

## Intuition

Model it as a **directed graph**: an edge `b → a` means "b must come before a". You can finish all
courses **iff you can order them so every edge points forward** — a **topological order** — which
exists **iff the graph has no directed cycle**.

So the question is really: *does this directed graph contain a cycle?*

**Kahn's algorithm** answers it naturally. A course with **in-degree 0** has no remaining
prerequisites — take it. Taking it removes its outgoing edges, which may free other courses.
If we can take all `numCourses` courses this way → no cycle. Courses on a cycle never reach
in-degree 0, so the count falls short.

```text
Example 2:  in-degree[0] = 1, in-degree[1] = 1  -> nobody is free -> 0 courses taken -> false
```

## Approach 1: Brute Force

For every course, run a DFS to see whether you can come back to it (cycle through that node).

- V DFS runs × O(V + E) each → **O(V · (V + E))**. Correct but repeats work; the 3-colour DFS or
  Kahn's algorithm do it in one pass.

## Approach 2: Optimal

Kahn's algorithm (BFS topological sort):

1. Build adjacency list `adj[b].push_back(a)` and `indeg[a]++` for each `[a, b]`.
2. Push every course with `indeg == 0` into a queue.
3. While the queue is non-empty:
   1. Pop `u`, increment `taken`.
   2. For each `v` in `adj[u]`: `indeg[v]--`; if it becomes 0, push `v`.
4. Return `taken == numCourses`.

Alternative: DFS with 3 colours (0 = unvisited, 1 = visiting, 2 = done); reaching a node with
colour 1 means a back edge → cycle → `false`.

## Dry Run

Example 3: edges `0→1, 0→2, 1→3, 2→3`; initial in-degrees `[0, 1, 1, 2]`

| step | pop | taken | in-degree updates | queue after |
|---|---|---|---|---|
| init | — | 0 | — | [0] |
| 1 | 0 | 1 | 1: 1→0 (push), 2: 1→0 (push) | [1, 2] |
| 2 | 1 | 2 | 3: 2→1 | [2] |
| 3 | 2 | 3 | 3: 1→0 (push) | [3] |
| 4 | 3 | 4 | — | [] |

`taken = 4 == numCourses` → **true**. (Pop order 0, 1, 2, 3 is a valid schedule.)

## Complexity

- **Time: O(V + E)** — each course enqueued once, each prerequisite edge processed once.
- **Space: O(V + E)** — adjacency list + in-degree array + queue.

## Edge Cases

- No prerequisites → every course has in-degree 0 → `true`.
- Self-dependency `[a, a]` → in-degree never reaches 0 → `false`.
- Disconnected groups of courses — Kahn handles them because all zero-in-degree nodes start in the queue.
- A cycle in one part of the graph makes the whole answer `false` even if other parts are fine.

## Follow-ups & Interview Tips

- **Course Schedule II** (LC 210): return the pop order itself (or `[]` if there's a cycle).
- **Parallel Courses** (LC 1136): minimum semesters = number of BFS levels in Kahn's algorithm.
- **Alien Dictionary**: build edges from adjacent words, then topological sort.
- Be explicit about **edge direction** (`b → a`) — mixing it up gives a reversed order (still
  correct for the yes/no question, wrong for Course Schedule II).
- Mention both Kahn (BFS) and DFS 3-colour approaches and when you'd pick each.

## Related Problems

- [Course Schedule II](https://leetcode.com/problems/course-schedule-ii/)
- [Parallel Courses](https://leetcode.com/problems/parallel-courses/)
- [Find Eventual Safe States](https://leetcode.com/problems/find-eventual-safe-states/)
- [Minimum Height Trees](https://leetcode.com/problems/minimum-height-trees/)
- [GFG – Prerequisite Tasks](https://www.geeksforgeeks.org/problems/prerequisite-tasks/1)
