---
title: "Clone linked list with random pointers"
number: 85
slug: 085-clone-linked-list-with-random-pointers
level: Advanced
difficulty: Medium
patterns: [hashmap, interleaving, linked-list]
link: https://leetcode.com/problems/copy-list-with-random-pointer/
---

## Problem

Each node has a `next` pointer and a `random` pointer that may point to any node in the list or be `nullptr`. Build a **deep copy**: brand-new nodes whose `next` and `random` pointers reproduce the original structure, with no pointer into the original list. Return the copy's head.

- **Input:** `head` (shown as `[val, randomIndex]` pairs)
- **Output:** head of the deep copy

## Example

```text
Input:  [[7,null],[13,0],[11,4],[10,2],[1,0]]
Output: [[7,null],[13,0],[11,4],[10,2],[1,0]]   (same shape, all new nodes)
```

## Approach

**Intuition:** the hard part is `random`: when you create copy B', the copy of B's random target may not exist yet. Either remember "original -> copy" in a map, or place each copy **right next to its original** so the copy of any node `X` is simply `X->next`.

Approach 1 (hash map), O(n) time and O(n) space:
1. Pass 1: `mp[node] = new Node(node->val)` for every node.
2. Pass 2: `mp[node]->next = mp[node->next]`, `mp[node]->random = mp[node->random]`.

Approach 2 (interleaving), O(n) time and O(1) extra space:
1. **Weave:** after every node `X`, insert its copy `X'`: `A A' B B' C C'`.
2. **Random:** for every original `X`: `X'->random = X->random ? X->random->next : nullptr`.
3. **Unweave:** restore `X->next = X'->next` and set `X'->next = X'->next ? X'->next->next : nullptr`.

## Dry Run

List `A(7) -> B(13)`, `B.random = A`:

| Phase | list / pointers |
|-------|-----------------|
| weave | A A' B B' |
| random | A'.random = null; B'.random = B.random->next = A' |
| unweave | original A B, copy A' B' |

## Complexity

- **Time:** O(n), three linear passes.
- **Space:** O(1) extra for interleaving (O(n) with the hash map); the output itself is O(n).

## Edge Cases

- Empty list: return `nullptr`.
- `random` pointing to itself (copy must point to its own copy).
- `random` null everywhere (plain copy).
- Several nodes with the same `random` target.

## Tips & Tricks

- "Deep copy" + "extra pointer" -> map original to copy (same idea as Clone Graph).
- The interleaving trick replaces the map with position: **copy of X is X->next**.
- Guard `X->random` for null before calling `->next`.
- Always restore the original list in the unweave step; the judge checks it.

## Interview Follow-ups

- Clone a graph (LeetCode 133), same map idea with DFS/BFS.
- Clone a binary tree with random pointers (map or interleaving with left child).
- Do it recursively with memoization (`clone(node)` returns `mp[node]` if present).
