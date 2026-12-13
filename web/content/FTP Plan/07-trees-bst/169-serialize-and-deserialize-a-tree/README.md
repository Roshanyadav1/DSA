---
title: "Serialize and deserialize a tree"
number: 169
slug: 169-serialize-and-deserialize-a-tree
level: Intermediate
difficulty: Hard
patterns: [dfs, design, string]
link: https://leetcode.com/problems/serialize-and-deserialize-binary-tree/
---

## Problem

Design two functions:

- `serialize(root)` turns a binary tree into a **string**.
- `deserialize(data)` rebuilds the **exact same tree** from that string.

Any format is allowed, as long as `deserialize(serialize(t))` reproduces the structure and values of `t`. Values can be negative.

## Example

```text
Input:  root = [1,2,3,null,null,4,5]

            1
           / \
          2   3
             / \
            4   5

serialize   -> "1,2,#,#,3,4,#,#,5,#,#,"
deserialize -> the same tree (level order [1,2,3,null,null,4,5])
```

## Approach

One traversal (preorder, say) is **ambiguous**: `[1,2]` could mean 2 is the left child or the right child. Add a **null marker `#`** for every missing child and the ambiguity disappears. Preorder with nulls determines exactly one tree, because when you read it back you always know whether the next token is a node or "stop here".

**Serialize (preorder):**
1. Null: append `#,`.
2. Otherwise append `val,`, then serialize left, then right.

**Deserialize:**
1. Split the string on commas into tokens, and keep a running index.
2. `build()`: read the next token. If it is `#`, return null. Otherwise create the node, then `node->left = build()` and `node->right = build()`.

## Dry Run

Deserializing `1,2,#,#,3,4,#,#,5,#,#,`:

| Token | Action | Pending (waiting for a child) |
|---|---|---|
| 1 | create 1, go to its left | 1.L |
| 2 | create 2 as 1.L | 2.L |
| # | 2.L = null | 2.R |
| # | 2.R = null, back to 1 | 1.R |
| 3 | create 3 as 1.R | 3.L |
| 4, #, # | 3.L = 4 (a leaf) | 3.R |
| 5, #, # | 3.R = 5 (a leaf) | done |

## Complexity

- **Time:** O(n) for both. Each node and each null marker is handled once.
- **Space:** O(n) for the string. The recursion depth is O(h).

## Edge Cases

- Empty tree: serialize gives `"#,"` and deserialize gives null.
- Negative and multi-digit values: use a delimiter and `stoi`, not single characters.
- A deep skewed tree: recursion depth n. Switch to a BFS-based format for about 10^5 nodes.

## Tips & Tricks

- Key insight: **null markers make a single traversal unique**. Without them you need two traversals (#170).
- Preorder is the natural choice because the root comes first, so you can create it before its children.
- BFS (level order with `null`) works too. That is the LeetCode display format.
- Common mistakes: forgetting markers for **both** null children of a leaf, and parsing digits one character at a time.
- For a **BST**, nulls aren't needed: the preorder alone works, using value bounds (LC 449).

## Interview Follow-ups

- Serialize a BST compactly with no null markers (LC 449).
- Serialize an N-ary tree (LC 428): store the child count per node.
- Find duplicate subtrees (LC 652): serialize each subtree and hash it.
- Compare two trees via their serializations, or check whether one is a subtree of another (LC 572).
