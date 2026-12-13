---
title: "Course schedule problem"
number: 192
slug: 192-course-schedule-problem
level: Intermediate
visualizer: topological-sort
related: dsa/14-graphs/problems/04-course-schedule
difficulty: Medium
patterns: [topological-sort, cycle-detection, bfs]
link: https://leetcode.com/problems/course-schedule/
---

> 📖 Full deep-dive with more approaches: [Course Schedule](../../../dsa/14-graphs/problems/04-course-schedule/)

## Problem

There are `numCourses` courses `0..numCourses-1`. `prerequisites[i] = [a, b]` means course `b` must be
taken **before** course `a`. Return `true` if all courses can be finished. (Course Schedule II asks for
a valid order instead; the same code returns it.)

- **Input:** `numCourses`, `prerequisites`
- **Output:** `bool` (and optionally an order)

## Example

```text
Input:  numCourses = 4, prerequisites = [[1,0],[2,0],[3,1],[3,2]]
        0 ---> 1 ---> 3
        |             ^
        +----> 2 -----+
Output: true     (order: 0, 1, 2, 3)

Input:  numCourses = 2, prerequisites = [[1,0],[0,1]]
Output: false    (0 needs 1 and 1 needs 0)
```

## Approach

Model each course as a node and each prerequisite `[a, b]` as an edge `b -> a`. All courses can be
finished **iff the graph has no directed cycle**, i.e. a topological order exists. Kahn's algorithm
builds that order and tells us if it got stuck.

1. Build `adj[b].push_back(a)` and `indeg[a]++` for every pair.
2. Queue every course with `indeg == 0` (no prerequisites).
3. Pop `u`, add it to the order, decrement `indeg` of its dependents; queue those reaching 0.
4. Return `order.size() == numCourses`.

## Dry Run

Example 1, `indeg = [0,1,1,2]`:

| Pop | Decrements | Queue after | Taken |
|---|---|---|---|
| - | - | [0] | 0 |
| 0 | 1→0, 2→0 | [1,2] | 1 |
| 1 | 3→1 | [2] | 2 |
| 2 | 3→0 | [3] | 3 |
| 3 | - | [] | 4 = numCourses, true |

## Complexity

- **Time:** O(V + E), courses plus prerequisite pairs.
- **Space:** O(V + E), adjacency list, in-degrees and queue.

## Edge Cases

- No prerequisites: always `true`.
- Self-dependency `[a, a]`: a cycle, `false`.
- Duplicate pairs: in-degree counts both, and both get decremented, still correct.

## Tips & Tricks

- "Prerequisites", "dependencies", "can all be finished" means cycle detection / topo sort.
- Watch the edge direction: `[a, b]` means `b -> a`.
- Kahn's gives both the yes/no answer and the order (Course Schedule II) for free.
- DFS alternative: 3-colour cycle detection (see #179).

## Interview Follow-ups

- Course Schedule II (return the order) and IV (answer reachability queries).
- Parallel Courses: minimum semesters = number of BFS levels.
- Alien Dictionary: derive edges from adjacent words, then topo sort.
