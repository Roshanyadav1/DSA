---
title: Binary Trees
slug: trees
order: 11
week: "Week 9"
summary: Hierarchical data with nodes and children — traversals (DFS & BFS), recursion on subtrees, and the "return info up the tree" pattern that solves most tree problems.
---

## What & Why

A **tree** is a hierarchy: one **root** at the top, and every other node has exactly **one
parent**. Think of a company org chart, a file system (folders inside folders), the HTML DOM, or
a family tree.

A **binary tree** restricts every node to at most **two children**: `left` and `right`.

Why trees matter:

- They are the natural model for anything **hierarchical** (file systems, DOM, JSON, ASTs in compilers).
- Special trees give fast operations: **BSTs** (ordered search), **heaps** (priority queues),
  **tries** (prefix search), **segment trees** (range queries).
- Tree problems are the best training ground for **recursion**: almost every answer is
  "solve for the left subtree, solve for the right subtree, combine".

## Core Concepts

### Anatomy

```text
                 1          <- root (depth 0)
               /   \
              2     3       <- depth 1  (2 and 3 are siblings, children of 1)
             / \     \
            4   5     6     <- depth 2  (4, 5, 6 are leaves: no children)

 height(tree) = 2 edges (or 3 nodes, depending on convention)
 subtree rooted at 2 = {2, 4, 5}
```

| Term | Meaning |
|---|---|
| Root | The top node (no parent) |
| Leaf | Node with no children |
| Edge | Link parent → child; a tree with n nodes has n-1 edges |
| Depth of node | Number of edges from the root to the node |
| Height of node | Number of edges on the longest path from the node down to a leaf |
| Level | All nodes at the same depth |
| Subtree | A node plus all its descendants |
| Ancestor / Descendant | Nodes on the path above / below |

> LeetCode's "maximum depth" counts **nodes** on the root-to-leaf path (so a single node has depth 1).
> Always clarify the convention.

### Node definition (LeetCode style)

```cpp
struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};
```

Building a tree by hand:

```cpp
TreeNode* root = new TreeNode(1);
root->left = new TreeNode(2);
root->right = new TreeNode(3);
root->left->left = new TreeNode(4);
```

### Types of binary trees

```text
 Full (0 or 2 kids)   Complete (filled left→right)   Perfect (all leaves same level)   Skewed (a "linked list")
        1                     1                              1                          1
       / \                   / \                            / \                          \
      2   3                 2   3                          2   3                          2
         / \               / \                            / \ / \                          \
        4   5             4   5                          4  5 6  7                          3
```

- **Balanced**: heights of left and right subtrees differ by at most 1 at every node → height O(log n).
- **Skewed**: height O(n) → recursion depth O(n) (stack overflow risk for 10^5 nodes).
- A **complete** tree can be stored in an array: children of index `i` are `2i+1` and `2i+2` (heaps!).

### Traversals

```text
         1
       /   \
      2     3
     / \
    4   5
```

| Traversal | Order | Result | Typical use |
|---|---|---|---|
| Preorder | Node, Left, Right | 1 2 4 5 3 | copy / serialize a tree |
| Inorder | Left, Node, Right | 4 2 5 1 3 | sorted order for BSTs |
| Postorder | Left, Right, Node | 4 5 2 3 1 | delete tree, compute heights/sizes |
| Level order (BFS) | level by level | 1 2 3 4 5 | shortest depth, views, per-level stats |

Mnemonic: the *pre/in/post* tells you when the **node** is visited relative to its children.

## Operations & Complexity

| Operation | Time | Space | Notes |
|---|---|---|---|
| Any traversal (pre/in/post/level) | O(n) | O(h) DFS, O(w) BFS | h = height, w = max width |
| Search for a value (general binary tree) | O(n) | O(h) | no ordering to exploit (unlike BST) |
| Height / size / sum | O(n) | O(h) | postorder recursion |
| Insert at a given position | O(1) once found | O(1) | finding the position is the cost |
| Level-order insert (complete tree) | O(n) | O(w) | BFS to first empty slot |
| LCA (general tree) | O(n) | O(h) | single postorder pass |
| Diameter | O(n) | O(h) | height recursion with a global max |

For a balanced tree `h = O(log n)`; for a skewed tree `h = O(n)`.

## Patterns & Templates

### Pattern 1: Recursive DFS traversal

**When to use:** visit every node; the order matters only for where you put the "work".

```cpp
void dfs(TreeNode* node, vector<int>& out) {
    if (!node) return;            // base case: empty subtree
    // out.push_back(node->val);  // preorder position
    dfs(node->left, out);
    out.push_back(node->val);     // inorder position
    dfs(node->right, out);
    // out.push_back(node->val);  // postorder position
}
```

### Pattern 2: Iterative traversal with an explicit stack

**When to use:** avoid recursion depth limits; interviewers often ask "now do it without recursion".

```cpp
vector<int> inorder(TreeNode* root) {
    vector<int> res; stack<TreeNode*> st; TreeNode* cur = root;
    while (cur || !st.empty()) {
        while (cur) { st.push(cur); cur = cur->left; }   // go as far left as possible
        cur = st.top(); st.pop();
        res.push_back(cur->val);                          // visit
        cur = cur->right;                                 // then the right subtree
    }
    return res;
}
```

### Pattern 3: BFS / level order with a queue

**When to use:** anything "per level": level averages, right side view, zigzag, minimum depth.

```cpp
vector<vector<int>> levelOrder(TreeNode* root) {
    vector<vector<int>> res; if (!root) return res;
    queue<TreeNode*> q; q.push(root);
    while (!q.empty()) {
        int sz = q.size(); vector<int> level;        // sz = number of nodes on this level
        for (int i = 0; i < sz; i++) {
            TreeNode* n = q.front(); q.pop();
            level.push_back(n->val);
            if (n->left) q.push(n->left);
            if (n->right) q.push(n->right);
        }
        res.push_back(level);
    }
    return res;
}
```

### Pattern 4: "Return info up" (bottom-up / postorder)

**When to use:** the answer for a node depends on answers from its subtrees — height, size,
balanced check, diameter, max path sum. Each call **returns** something to its parent; optionally
update a global answer on the way.

```cpp
int best = 0;
int height(TreeNode* node) {                 // returns height in nodes
    if (!node) return 0;
    int L = height(node->left), R = height(node->right);
    best = max(best, L + R);                 // e.g. diameter through this node (edges)
    return 1 + max(L, R);
}
```

Worked example on the tree above: `height(4)=1`, `height(5)=1`, `height(2)=2` (diameter candidate
1+1=2), `height(3)=1`, `height(1)=3` (candidate 2+1=3) → diameter = 3 edges (4-2-1-3).

### Pattern 5: "Pass info down" (top-down / preorder)

**When to use:** the node needs context from its ancestors — current depth, path sum so far,
allowed `(min, max)` range (BST validation), path string.

```cpp
void walk(TreeNode* node, int depth, int& maxDepth) {
    if (!node) return;
    maxDepth = max(maxDepth, depth);
    walk(node->left,  depth + 1, maxDepth);
    walk(node->right, depth + 1, maxDepth);
}
```

### Pattern 6: Two-tree recursion

**When to use:** compare / merge two trees (Same Tree, Symmetric Tree, Subtree of Another Tree).

```cpp
bool same(TreeNode* a, TreeNode* b) {
    if (!a || !b) return a == b;             // both null -> true; one null -> false
    return a->val == b->val && same(a->left, b->left) && same(a->right, b->right);
}
```

## Common Pitfalls

- Forgetting the **null base case** → segmentation fault on `node->left`.
- Mixing up depth conventions (edges vs nodes). Diameter on LeetCode is in **edges**; max depth in **nodes**.
- In BFS, using `q.size()` inside the `for` condition while pushing children changes the bound —
  save `int sz = q.size()` first.
- Recomputing heights inside another recursion (e.g., calling `height()` at every node for
  diameter/balanced) makes it **O(n^2)**. Return heights bottom-up in one pass instead.
- Skewed trees with 10^5 nodes can overflow the call stack with recursion — mention the iterative alternative.
- Memory leaks in hand-built trees in C++ — fine for practice, but know how to free with a postorder delete.
- Treating a generic binary tree like a BST (assuming `left < node < right`) — only BSTs guarantee that.

## Problems in this Topic

- [01 · Binary Tree Traversals](./problems/01-binary-tree-traversals/) — pre/in/post order, recursive and iterative.
- [03 · Maximum Depth](./problems/02-maximum-depth/) — `1 + max(left, right)`.
- [04 · Invert Binary Tree](./problems/03-invert-binary-tree/) — swap children at every node.
- [05 · Diameter of Binary Tree](./problems/04-diameter-of-binary-tree/) — return height, update global `L + R`.
- [02 · Level Order Traversal](./problems/05-level-order-traversal/) — BFS with a queue, snapshot `q.size()` per level.
- [06 · Lowest Common Ancestor](./problems/06-lowest-common-ancestor/) — the node where p and q split into different subtrees.

## Checklist

- [ ] I can define root, leaf, depth, height, level, subtree and explain edges-vs-nodes conventions.
- [ ] I can build a tree by hand in C++ with `TreeNode` and print its traversals.
- [ ] I can write preorder, inorder and postorder recursively **and** iteratively.
- [ ] I can write level-order BFS and adapt it to right-side view / zigzag / level averages.
- [ ] I can decide whether a problem needs info passed **down** (top-down) or returned **up** (bottom-up).
- [ ] I can solve diameter / balanced tree in O(n) without recomputing heights.
- [ ] I can find the LCA of two nodes in a general binary tree and explain why it works.
- [ ] I can state time O(n) and space O(h) for tree DFS and explain the skewed-tree worst case.
