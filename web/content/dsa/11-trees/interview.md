---
title: Binary Trees – Interview Questions
type: interview
---

## Conceptual Questions

### Q1. What is the difference between a tree and a graph?

A tree is a **connected, acyclic** graph with exactly `n-1` edges for `n` nodes, and (when rooted)
every node except the root has exactly one parent. A general graph may have cycles, multiple
components, and nodes reachable by multiple paths.

### Q2. What are depth and height, and how do they differ?

**Depth** of a node = edges from the root down to it. **Height** of a node = edges on the longest
path from it down to a leaf. The tree's height = height of the root = max depth of any node.
LeetCode's "max depth" counts nodes instead of edges — always confirm.

### Q3. Explain preorder, inorder, postorder and give a use case for each.

- **Preorder (N L R)**: copying/serializing a tree — you create the parent before children.
- **Inorder (L N R)**: on a BST yields sorted order.
- **Postorder (L R N)**: deleting a tree or computing heights/sizes — children are done before the parent.

### Q4. What is the time and space complexity of tree traversal?

Time **O(n)** — every node visited once. Space for DFS is **O(h)** (recursion/explicit stack),
which is O(log n) for balanced trees and O(n) for skewed ones. BFS uses **O(w)** where w is the
maximum width (up to ~n/2 for a perfect tree's last level).

### Q5. Full vs complete vs perfect vs balanced binary tree?

- **Full**: every node has 0 or 2 children.
- **Complete**: all levels full except possibly the last, which fills left to right (heaps).
- **Perfect**: all internal nodes have 2 children and all leaves are at the same level (2^(h+1) - 1 nodes).
- **Balanced**: at every node the left/right subtree heights differ by at most 1 → height O(log n).

### Q6. How do you do inorder traversal without recursion? Without a stack?

With a stack: push left chain, pop & visit, move to right child. Without a stack: **Morris
traversal** — temporarily link each node's inorder predecessor's right pointer back to the node,
giving O(1) extra space; links are restored as you go.

### Q7. When do you use BFS vs DFS on a tree?

BFS when the question is about **levels** or the **closest/shallowest** node (min depth, right
view, level averages). DFS for **paths**, subtree aggregates (height, sum, diameter), and
anything recursive. DFS uses less memory on wide trees; BFS on deep trees.

### Q8. What is the "top-down" vs "bottom-up" approach in tree recursion?

**Top-down** passes information *into* children as parameters (current depth, running sum, valid
range). **Bottom-up** returns information *out* of children (height, size, "is balanced") and
combines it at the parent. Many problems (diameter, max path sum) are bottom-up with a global answer.

### Q9. Why is the naive "check balanced at every node using height()" O(n^2), and how to fix it?

Calling `height()` (O(subtree size)) at every node sums to O(n^2) for skewed trees. Fix: one
postorder pass that returns the height, or `-1` as a sentinel when any subtree is unbalanced — O(n).

### Q10. How many structurally different binary trees have n nodes?

The **Catalan number** C(n) = (2n)! / ((n+1)! n!): 1, 1, 2, 5, 14, 42... (LC 96 "Unique BSTs").

### Q11. Can you uniquely reconstruct a binary tree from traversals?

Preorder + inorder or postorder + inorder → **yes** (with distinct values). Preorder + postorder →
not in general (unique only for full binary trees). A single traversal with null markers (`#`) is
also enough — that's how serialization works.

### Q12. How would you find the LCA of two nodes in a binary tree?

Recurse: if the node is null or equals p or q, return it. Recurse left and right. If both return
non-null, the current node is where p and q split → it is the LCA. Otherwise return whichever
side is non-null. O(n) time, O(h) space.

## Coding Questions Asked Frequently

| Problem | Companies | Key idea |
|---|---|---|
| Maximum Depth of Binary Tree | Amazon, LinkedIn, Microsoft | `1 + max(L, R)` |
| Invert Binary Tree | Google, Amazon | Swap children recursively |
| Level Order Traversal | Amazon, Meta, Microsoft | BFS with level size snapshot |
| Diameter of Binary Tree | Meta, Amazon, Google | Height return + global L+R |
| Lowest Common Ancestor | Meta, Amazon, Microsoft, LinkedIn | Split point of p and q |
| Binary Tree Right Side View | Meta, Amazon, Bloomberg | Last node per level |
| Serialize and Deserialize | Google, Meta, Amazon, Uber | Preorder with null markers |
| Binary Tree Maximum Path Sum | Meta, Google, Amazon | Single-branch gain, clamp at 0 |
| Construct from Preorder & Inorder | Amazon, Microsoft, Bloomberg | Root index split + hashmap |
| Symmetric Tree | Amazon, Microsoft, LinkedIn | Mirror recursion |

## How to Talk Through It

- **Clarify the input**: Can the tree be empty? Are values unique? Can they be negative? Is it a
  BST or a general binary tree? Depth in nodes or edges?
- **State the recursive contract** before coding: "`f(node)` returns the height of the subtree
  rooted at node." A clear contract makes the base case and combination obvious.
- **Choose top-down vs bottom-up** out loud: "I need info from both children before deciding at
  the parent, so postorder / bottom-up."
- **Draw a small tree** (5-7 nodes) and trace your recursion — show return values flowing up.
- **Complexity**: O(n) time; O(h) space — mention O(log n) balanced vs O(n) skewed.
- **Offer the iterative version** if asked about deep trees / stack overflow.
- **Test with edge cases**: empty tree, single node, skewed (linked-list-like) tree, perfect tree.
