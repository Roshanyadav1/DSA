---
title: Graphs – Practice Set
type: practice
---

## Easy

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Find if Path Exists in Graph | BFS / DFS / DSU | https://leetcode.com/problems/find-if-path-exists-in-graph/ | Build adjacency list, search from source. |
| 2 | Find the Town Judge | In/out degree | https://leetcode.com/problems/find-the-town-judge/ | Judge has in-degree n-1, out-degree 0. |
| 3 | Find Center of Star Graph | Degree | https://leetcode.com/problems/find-center-of-star-graph/ | The center appears in the first two edges. |
| 4 | Flood Fill | Grid DFS | https://leetcode.com/problems/flood-fill/ | Return early if the new color equals the old. |
| 5 | Island Perimeter | Grid counting | https://leetcode.com/problems/island-perimeter/ | 4 per land cell minus 2 per shared edge. |
| 6 | BFS of Graph (GFG) | BFS | https://www.geeksforgeeks.org/problems/bfs-traversal-of-graph/1 | Mark visited when pushing. |
| 7 | DFS of Graph (GFG) | DFS | https://www.geeksforgeeks.org/problems/depth-first-traversal-for-a-graph/1 | Recursive, neighbours in given order. |

## Medium

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Number of Islands | Grid flood fill | https://leetcode.com/problems/number-of-islands/ | Each new '1' starts a DFS that sinks the island. |
| 2 | Rotting Oranges | Multi-source BFS | https://leetcode.com/problems/rotting-oranges/ | Push all rotten oranges first; count levels. |
| 3 | Course Schedule | Topological sort | https://leetcode.com/problems/course-schedule/ | Kahn: processed count == n means no cycle. |
| 4 | Clone Graph | BFS + hashmap | https://leetcode.com/problems/clone-graph/ | Map original → copy; create on first sight. |
| 5 | Network Delay Time | Dijkstra | https://leetcode.com/problems/network-delay-time/ | Max over shortest distances. |
| 6 | Redundant Connection | Union-Find | https://leetcode.com/problems/redundant-connection/ | First edge whose endpoints are already connected. |
| 7 | Cheapest Flights Within K Stops | Bellman-Ford (K+1 rounds) | https://leetcode.com/problems/cheapest-flights-within-k-stops/ | Relax from a copy of last round's distances. |
| 8 | Min Cost to Connect All Points | MST (Prim / Kruskal) | https://leetcode.com/problems/min-cost-to-connect-all-points/ | Dense graph → O(n²) Prim. |

## Hard

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Word Ladder | BFS on implicit graph | https://leetcode.com/problems/word-ladder/ | Neighbours = one-letter changes in the word set. |
| 2 | Alien Dictionary (GFG) | Topological sort | https://www.geeksforgeeks.org/problems/alien-dictionary/1 | Compare adjacent words to get edges. |
| 3 | Swim in Rising Water | Dijkstra (minimax) / binary search | https://leetcode.com/problems/swim-in-rising-water/ | Path cost = max cell on the path. |
| 4 | Critical Connections in a Network | Tarjan bridges | https://leetcode.com/problems/critical-connections-in-a-network/ | low[v] > disc[u] → bridge. |
| 5 | Reconstruct Itinerary | Hierholzer (Eulerian path) | https://leetcode.com/problems/reconstruct-itinerary/ | Postorder DFS with lexical min-heap. |
| 6 | Bus Routes | BFS over routes | https://leetcode.com/problems/bus-routes/ | Nodes = routes, not stops. |
| 7 | Making A Large Island | Component labelling | https://leetcode.com/problems/making-a-large-island/ | Label islands with sizes, try each 0. |
| 8 | Longest Increasing Path in a Matrix | DFS + memo on DAG | https://leetcode.com/problems/longest-increasing-path-in-a-matrix/ | Increasing edges form a DAG. |

## Revision Plan

| Day | What to do |
|---|---|
| Day 1 | Write BFS, DFS, Kahn, Dijkstra, DSU templates from memory. Solve all Easy + Number of Islands. |
| Day 3 | Rotting Oranges, Course Schedule (+ Course Schedule II), Clone Graph, Network Delay Time. |
| Day 7 | Redundant Connection, Cheapest Flights (Bellman-Ford), Min Cost to Connect All Points (both MSTs), Pacific Atlantic Water Flow. |
| Day 21 | Timed: Word Ladder (30 min) + Alien Dictionary (35 min). Re-derive the algorithm-choice decision tree aloud. |
