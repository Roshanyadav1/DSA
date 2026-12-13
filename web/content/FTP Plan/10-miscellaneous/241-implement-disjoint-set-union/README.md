---
title: "Implement Disjoint Set Union (DSU)"
number: 241
slug: 241-implement-disjoint-set-union
level: System Design & DSU
visualizer: union-find
difficulty: Medium
patterns: [union-find, design]
link: https://www.geeksforgeeks.org/problems/disjoint-set-union-find/1
---

## Problem

Implement a **Disjoint Set Union** (Union-Find) over elements `0..n-1`, where every element starts in its own set:

- `find(x)`: return the representative (root) of `x`'s set.
- `unite(a, b)`: merge the sets containing `a` and `b`. Return `false` if they were already in the same set.
- `connected(a, b)`: `true` if `a` and `b` are in the same set.
- `components()`: the current number of disjoint sets.

Practice on LeetCode with *Number of Provinces* (547) and *Redundant Connection* (684).

## Example

```text
n = 5   sets: {0} {1} {2} {3} {4}
unite(0,1)        -> true      {0,1} {2} {3} {4}
unite(2,3)        -> true      {0,1} {2,3} {4}
connected(0,1)    -> true
connected(1,2)    -> false
unite(1,3)        -> true      {0,1,2,3} {4}
connected(0,2)    -> true
unite(0,3)        -> false     (already together)
components()      -> 2
```

## Approach

**Intuition:** Represent each set as a **tree**, where every node points to a parent and the root is the set's name. Two elements are in the same set exactly when they reach the same root. Merging is just pointing one root at the other. Two optimisations keep the trees almost flat:
- **Union by size/rank:** hang the smaller tree under the larger, so height grows only logarithmically.
- **Path compression:** during `find`, point every visited node directly at the root, which makes future finds nearly O(1).

With both, each operation costs O(α(n)) amortised. α is the inverse Ackermann function, which is ≤ 4 for any realistic n.

Brute force: keep a `label[]` array and relabel a whole set on union. Find is O(1) but union is O(n).

1. `parent[i] = i`, `size[i] = 1`, `count = n`.
2. `find(x)`: if `parent[x] != x`, set `parent[x] = find(parent[x])` (compression). Return `parent[x]`.
3. `unite(a, b)`: `ra = find(a)`, `rb = find(b)`. If they are equal, return `false`. Otherwise attach the smaller root under the larger, add the sizes, decrement `count`, and return `true`.
4. `connected(a, b) = find(a) == find(b)`.

## Dry Run

| Op | parent after | size of roots | count |
|----|--------------|---------------|-------|
| init | [0,1,2,3,4] | all 1 | 5 |
| unite(0,1) | [0,0,2,3,4] | 0:2 | 4 |
| unite(2,3) | [0,0,2,2,4] | 0:2, 2:2 | 3 |
| unite(1,3) | find(1)=0, find(3)=2, equal size → [0,0,0,2,4] | 0:4 | 2 |
| connected(0,2) | find(2)=0 → true | | 2 |
| find(3) | 3→2→0, compress: parent[3]=0 → [0,0,0,0,4] | | 2 |

## Complexity

- **Time:** O(α(n)) amortised per `find`/`unite`, thanks to union by size plus path compression. Building is O(n).
- **Space:** O(n), for the `parent` and `size` arrays.

## Edge Cases

- `unite(x, x)` returns `false` and changes nothing.
- Uniting two elements already in the same set returns `false`. This is how cycles are detected in graphs.
- Recursive `find` on a long chain (before compression) can be deep. Iterative `find` avoids stack overflow.
- Elements that are not `0..n-1` (strings, coordinates): map them to ids with a hash map first.

## Tips & Tricks

- Use DSU for "are these connected?" with edges **only being added**, dynamic connectivity, grouping, or cycle detection in undirected graphs.
- `unite` returning `false` means the edge closes a cycle (Redundant Connection, Kruskal's).
- Always use **both** optimisations. Either one alone gives O(log n), and both together give near O(1).
- Track `count` inside `unite` to answer "number of components" in O(1).
- Common mistake: comparing `parent[a] == parent[b]` instead of `find(a) == find(b)`.

## Interview Follow-ups

- Number of Provinces / Connected Components (LeetCode 547, 323).
- Accounts Merge (LeetCode 721): DSU over string keys.
- Number of Islands II (LeetCode 305): online island counting as land is added.
- DSU with rollback (no path compression) for offline queries, or weighted DSU for ratio queries (LeetCode 399).
