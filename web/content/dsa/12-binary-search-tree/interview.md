---
title: Binary Search Tree – Interview Questions
type: interview
---

## Conceptual Questions

### Q1. What is a BST and what property must hold?

A binary tree where, for **every** node, all keys in its left subtree are smaller and all keys in
its right subtree are larger. Consequently, an inorder traversal produces keys in sorted order.

### Q2. What are the time complexities of BST operations?

Search, insert and delete are all **O(h)**. For a balanced tree h = O(log n); for a degenerate
(skewed) tree h = O(n), e.g., inserting already-sorted keys.

### Q3. How do you delete a node with two children?

Replace its value with its **inorder successor** (leftmost node in the right subtree) — or the
inorder predecessor — then delete that successor from the right subtree. The successor has at most
one child (no left child), so its deletion is an easy case.

### Q4. Why is checking `left->val < node->val < right->val` at each node not enough to validate a BST?

That checks only parent-child pairs. A node deep in the right subtree could be smaller than an
ancestor (e.g., root 5, right child 6, 6's left child 3). You must pass a `(low, high)` range down,
or check the inorder sequence is strictly increasing.

### Q5. What is a self-balancing BST? Name two.

A BST that restructures itself (rotations) after inserts/deletes to keep height O(log n).
**AVL trees** (strict: balance factor in {-1,0,1}, faster lookups) and **Red-Black trees** (looser,
fewer rotations, faster inserts — used by `std::map`/`std::set`, Java `TreeMap`).

### Q6. BST vs hash table — when do you prefer a BST?

Hash tables give O(1) average lookup but **no order**. Prefer a (balanced) BST when you need
sorted iteration, min/max, floor/ceiling, range queries, k-th element, or guaranteed O(log n)
worst case (no hash collisions).

### Q7. How do you find the inorder successor of a node?

If it has a right subtree: the leftmost node there. Otherwise, descend from the root: every time
you go **left**, the current node is a candidate successor; the last candidate is the answer. O(h).

### Q8. How can you find the k-th smallest element efficiently, including with frequent updates?

Iterative inorder and stop at the k-th node: O(h + k). With frequent inserts/deletes, **augment
each node with its subtree size**; then at each node compare k with `size(left) + 1` and go left or
right → O(h) per query (an "order statistic tree").

### Q9. How do you build a balanced BST from a sorted array?

Pick the middle element as the root, recursively build the left half as the left subtree and the
right half as the right subtree. O(n) time; height ⌈log2(n+1)⌉.

### Q10. How many different BSTs can be formed with keys 1..n?

The Catalan number C(n): 1, 1, 2, 5, 14, ... Each key i as the root gives C(i-1) · C(n-i) trees.

### Q11. What do `lower_bound` and `upper_bound` return on a `std::set`?

`lower_bound(x)`: iterator to the first element **≥ x** (ceiling). `upper_bound(x)`: first element
**> x**. Floor(x) = `prev(upper_bound(x))` if it isn't `begin()`. Use the member functions (O(log n)),
not `std::lower_bound` (O(n) on set iterators).

### Q12. How do you handle duplicate keys in a BST?

Options: store a frequency counter per node; or always route equal keys to the same side (e.g.,
left subtree holds `<=`); or use `std::multiset`. Clarify with the interviewer, since validation
rules change (`<` vs `<=`).

## Coding Questions Asked Frequently

| Problem | Companies | Key idea |
|---|---|---|
| Validate Binary Search Tree | Amazon, Meta, Microsoft, Bloomberg | Bounds passed down / inorder increasing |
| Kth Smallest Element in a BST | Amazon, Google, Uber | Iterative inorder with early stop |
| Lowest Common Ancestor of a BST | Amazon, Meta, LinkedIn | First node between p and q |
| Insert into a BST | Amazon, Microsoft | New leaf at the end of the search path |
| Delete Node in a BST | Microsoft, Amazon, Oracle | Successor replacement |
| Binary Search Tree Iterator | Meta, Google, Microsoft | Stack of left spine, amortized O(1) |
| Convert Sorted Array to BST | Amazon, Adobe | Middle element root |
| Recover Binary Search Tree | Amazon, Microsoft | Find two inversions in inorder |
| Two Sum IV (BST) | Amazon, Meta | Inorder + two pointers |

## How to Talk Through It

- **Say the magic words early**: "Since it's a BST, inorder traversal gives sorted order" or
  "I can discard one subtree at every step, so this is O(h)."
- **Distinguish O(h) from O(log n)**: say "O(log n) if balanced, O(n) worst case for a skewed tree."
- **Clarify duplicates and value ranges** (INT_MIN/INT_MAX present? → use `long long` bounds).
- For modification problems (insert/delete), **draw the before/after** and explain how pointers are
  reattached; mention that recursion returning the new subtree root keeps the code clean.
- Offer **iterative** versions for O(1) space (search, insert, LCA) — interviewers like it.
- If asked about production use, mention `std::map`/`std::set` (red-black trees) and B-trees in databases.
