---
title: Binary Search Tree
slug: binary-search-tree
order: 12
week: "Week 10"
summary: A binary tree with the ordering rule left < node < right, giving O(h) search/insert/delete and sorted order via inorder traversal.
---

## What & Why

A **Binary Search Tree (BST)** is a binary tree with one extra rule, applied at **every** node:

> all values in the **left** subtree are **smaller** than the node, and all values in the
> **right** subtree are **larger**.

It is **binary search, stored as a tree**. At each node you can throw away half of the remaining
tree (if balanced) — just like halving a sorted array — but unlike an array, inserting and
deleting don't require shifting elements.

Real-world uses:

- `std::set` / `std::map` in C++ are **self-balancing BSTs** (red-black trees): O(log n) insert,
  erase, find, and ordered iteration.
- Database indexes (B-trees are the multi-way cousin of BSTs).
- Any "ordered dictionary" need: floor/ceiling queries, range queries, k-th smallest.

## Core Concepts

### The BST property

```text
              8
            /   \
           3     10
          / \      \
         1   6      14
            / \     /
           4   7   13

 every node in 3's subtree  < 8 < every node in 10's subtree
 every node in 6's subtree is between 3 and 8  (4, 7)
```

**Inorder traversal (Left, Node, Right) of a BST visits values in sorted order:**
`1 3 4 6 7 8 10 13 14`. This single fact solves a huge fraction of BST problems.

### It's a *global* rule, not a parent-child rule

```text
          5
         / \
        1   6           <- NOT a BST: 3 is in 5's RIGHT subtree but 3 < 5
           / \
          3   7
```

Each node only compares fine with its parent (6 > 5? 3 < 6? 7 > 6?) — but 3 violates the rule
relative to its grandparent. Validation must carry a `(low, high)` range down the tree.

### Height determines everything

```text
 Balanced (insert 4,2,6,1,3,5,7)        Degenerate (insert 1,2,3,4,5 in order)
            4                            1
          /   \                           \
         2     6                           2
        / \   / \                           \
       1   3 5   7                           3 ...   height = n
   height = log2(n)
```

All BST operations cost **O(h)**. Balanced → O(log n); inserting sorted data into a plain BST →
a linked list → O(n). **Self-balancing** trees (AVL, Red-Black) rotate nodes to keep `h = O(log n)`.

### Duplicates

Classic definition: no duplicates. If needed, either store a `count` in each node or consistently
send equal keys to one side (e.g., `<=` goes left). `std::multiset` allows duplicates.

### Inorder successor / predecessor

- **Successor** of node x = smallest value greater than x: if x has a right subtree → leftmost node
  of it; else the nearest ancestor for which x is in the *left* subtree.
- **Predecessor**: mirror image (rightmost of left subtree).

## Operations & Complexity

| Operation | Average (balanced) | Worst (skewed) | Space | Notes |
|---|---|---|---|---|
| Search | O(log n) | O(n) | O(1) iterative | go left/right by comparison |
| Insert | O(log n) | O(n) | O(1) iterative | new node always becomes a leaf |
| Delete | O(log n) | O(n) | O(h) recursive | 3 cases (leaf / 1 child / 2 children) |
| Min / Max | O(log n) | O(n) | O(1) | leftmost / rightmost node |
| Inorder (sorted) traversal | O(n) | O(n) | O(h) | |
| Kth smallest | O(h + k) | O(n) | O(h) | iterative inorder, stop at k |
| Floor / Ceil | O(log n) | O(n) | O(1) | track best candidate while descending |
| Validate BST | O(n) | O(n) | O(h) | range check or inorder increasing |
| Build from sorted array | O(n) | O(n) | O(log n) | pick middle as root → balanced |

## Patterns & Templates

### Pattern 1: Search / descend by comparison

**When to use:** find, insert, floor/ceil, LCA in a BST, closest value. One path from root to leaf.

```cpp
TreeNode* search(TreeNode* root, int key) {
    while (root && root->val != key)
        root = key < root->val ? root->left : root->right;   // discard half
    return root;
}
```

Worked example: search 7 in the tree above → 8 (go left) → 3 (go right) → 6 (go right) → 7 found.

### Pattern 2: Insert (recursive, returns the new subtree root)

```cpp
TreeNode* insert(TreeNode* root, int val) {
    if (!root) return new TreeNode(val);             // empty spot found: new leaf
    if (val < root->val) root->left = insert(root->left, val);
    else                 root->right = insert(root->right, val);
    return root;
}
```

### Pattern 3: Delete (three cases)

```cpp
TreeNode* erase(TreeNode* root, int key) {
    if (!root) return nullptr;
    if (key < root->val) root->left = erase(root->left, key);
    else if (key > root->val) root->right = erase(root->right, key);
    else {
        if (!root->left)  { TreeNode* r = root->right; delete root; return r; }  // 0 or 1 child
        if (!root->right) { TreeNode* l = root->left;  delete root; return l; }
        TreeNode* succ = root->right;                 // 2 children: inorder successor
        while (succ->left) succ = succ->left;
        root->val = succ->val;                        // copy successor value here
        root->right = erase(root->right, succ->val);  // delete successor from right subtree
    }
    return root;
}
```

```text
Delete 3 (two children) from:      8                  8
                                  / \                / \
                                 3   10     ==>     4   10
                                / \                / \
                               1   6              1   6
                                  / \                  \
                                 4   7                  7
successor of 3 = leftmost of right subtree = 4
```

### Pattern 4: Inorder = sorted

**When to use:** kth smallest, validate BST, two-sum in BST, recover swapped nodes, convert to
sorted list, minimum absolute difference.

```cpp
void inorder(TreeNode* n, TreeNode*& prev, bool& ok) {
    if (!n || !ok) return;
    inorder(n->left, prev, ok);
    if (prev && prev->val >= n->val) ok = false;    // must be strictly increasing
    prev = n;
    inorder(n->right, prev, ok);
}
```

### Pattern 5: Range (bounds) passed down

**When to use:** validate BST, trim BST to `[low, high]`, range sum of BST.

```cpp
bool valid(TreeNode* n, long long lo, long long hi) {
    if (!n) return true;
    if (n->val <= lo || n->val >= hi) return false;
    return valid(n->left, lo, n->val) && valid(n->right, n->val, hi);
}
```

### Pattern 6: Build a balanced BST from sorted data

```cpp
TreeNode* build(const vector<int>& a, int l, int r) {
    if (l > r) return nullptr;
    int m = l + (r - l) / 2;                         // middle element becomes the root
    TreeNode* root = new TreeNode(a[m]);
    root->left = build(a, l, m - 1);
    root->right = build(a, m + 1, r);
    return root;
}
```

### C++ STL: `set` / `map` are balanced BSTs

```cpp
set<int> s = {1, 3, 6, 8};
auto it = s.lower_bound(5);   // first >= 5  -> 6   (ceiling)
auto jt = s.upper_bound(6);   // first >  6  -> 8
// floor(5): it = s.upper_bound(5); if (it != s.begin()) --it;  -> 3
```

## Common Pitfalls

- Validating by comparing a node only with its **direct children** — misses grandparent violations.
- Using `int` bounds `INT_MIN/INT_MAX` in validation — fails when a node actually equals
  `INT_MIN`/`INT_MAX`. Use `long long` bounds or `nullptr`-able pointers.
- Forgetting to **reassign** the child pointer in recursive insert/delete (`root->left = insert(...)`).
- Assuming O(log n) — a plain BST built from sorted input is O(n) per operation.
- Deleting a node with two children by just unlinking it — you must replace it with the inorder
  successor (or predecessor).
- Ignoring duplicates: clarify how equal keys are handled.
- Treating `std::set` iterators as random access — `next(it, k)` is O(k).

## Problems in this Topic

- [01 · Insert into a BST](./problems/01-insert-into-bst/) — descend by comparison, attach a new leaf.
- [02 · Validate BST](./problems/02-validate-bst/) — pass `(low, high)` bounds down, or check inorder is increasing.
- [03 · Kth Smallest Element in a BST](./problems/03-kth-smallest-in-bst/) — inorder traversal, stop at the k-th visit.
- [04 · LCA of a BST](./problems/04-lca-of-bst/) — first node whose value lies between p and q.

## Checklist

- [ ] I can state the BST property and explain why it's a subtree-wide (global) rule.
- [ ] I can search, insert and delete (all 3 cases) in a BST from memory.
- [ ] I know inorder traversal of a BST is sorted and can use it for kth smallest / validation.
- [ ] I can validate a BST with min/max bounds without integer-overflow bugs.
- [ ] I can find floor, ceiling, successor and predecessor in O(h).
- [ ] I can explain why a BST degrades to O(n) and what AVL/Red-Black trees fix.
- [ ] I can use `std::set` / `std::map` with `lower_bound` / `upper_bound` as a balanced BST.
- [ ] I can build a height-balanced BST from a sorted array.
