---
title: Linked List
slug: linked-list
order: 9
week: "Week 8"
summary: A chain of nodes connected by pointers that gives O(1) insertion and deletion at known positions, mastered through pointer rewiring, dummy nodes and fast/slow pointers.
---

## What & Why

A **linked list** stores elements in **nodes** scattered anywhere in memory; each node holds a value
and a pointer to the **next** node. The list is accessed through a pointer to the first node, the
**head**. The last node points to `nullptr`.

```text
 head
  |
  v
+---+---+    +---+---+    +---+---+    +---+------+
| 1 | *-+--->| 2 | *-+--->| 3 | *-+--->| 4 | null |
+---+---+    +---+---+    +---+---+    +---+------+
 val next
```

**Why use it instead of an array?**

- Insert/delete at a known node is **O(1)** — just rewire pointers; no shifting.
- Grows one node at a time — no reallocation/copy like `vector` resizing.
- Building block for stacks, queues, LRU caches (hash map + doubly linked list), adjacency lists,
  hash-table chaining.

**Downside:** no random access. To reach the k-th node you must walk k steps → O(n). Also worse cache
locality and extra memory per node for the pointer(s).

**Real-world analogy:** a treasure hunt. Each clue (node) tells you where the next clue is. You can't
jump to clue #7; you have to follow the chain.

## Core Concepts

### Node definition (LeetCode style)

```cpp
struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* nxt) : val(x), next(nxt) {}
};
```

### Variants

```text
Singly linked:   [1] -> [2] -> [3] -> null

Doubly linked:   null <- [1] <-> [2] <-> [3] -> null      (prev + next; O(1) delete given node)

Circular:        [1] -> [2] -> [3]
                  ^              |
                  +--------------+
```

### Array vs linked list memory

```text
vector<int>:  | 1 | 2 | 3 | 4 |        contiguous → a[i] is base + i*4 → O(1)
list:         [1]@0x80 → [2]@0x10 → [3]@0xF0 → [4]@0x44     scattered → walk to reach i
```

### Key ideas you'll use in every problem

1. **Pointer rewiring order matters.** Save `next` before you overwrite it, or you lose the rest of the list.
2. **Dummy (sentinel) node.** Put a fake node before the head so inserting/deleting at the head is not a
   special case. Return `dummy.next`.
3. **Fast & slow pointers (Floyd).** `slow` moves 1 step, `fast` moves 2. Finds the middle, detects
   cycles, finds the cycle start.
4. **Two pointers with a gap.** Move `fast` k steps ahead, then move both → when `fast` hits the end,
   `slow` is k from the end.
5. **Recursion on lists.** `f(head)` = combine `head` with `f(head->next)` — elegant but uses O(n) stack.

## Operations & Complexity

| Operation | Time | Space | Notes |
|---|---|---|---|
| Access k-th element | O(n) | O(1) | must traverse |
| Search for a value | O(n) | O(1) | |
| Insert at head | O(1) | O(1) | `node->next = head; head = node;` |
| Insert at tail | O(n) / O(1) with tail pointer | O(1) | |
| Insert after a given node | O(1) | O(1) | |
| Delete head | O(1) | O(1) | remember to `delete` in real code |
| Delete a given node (singly) | O(n) | O(1) | need predecessor (O(1) trick: copy next's value) |
| Delete a given node (doubly) | O(1) | O(1) | has `prev` pointer |
| Reverse | O(n) | O(1) | iterative 3-pointer |
| Find middle / detect cycle | O(n) | O(1) | fast & slow pointers |
| `std::list` splice | O(1) | O(1) | moves nodes between lists |

## Patterns & Templates

### Pattern 1: Traversal

**When to use:** counting, searching, printing, converting to a vector.

```cpp
for (ListNode* cur = head; cur != nullptr; cur = cur->next) {
    // use cur->val
}
```

**Worked example:** list `1→2→3` → visits 1, 2, 3; length 3.

### Pattern 2: Dummy node

**When to use:** building a new list (merge, partition) or deleting nodes that might include the head.

```cpp
ListNode dummy(0);
ListNode* tail = &dummy;
// ... tail->next = someNode; tail = tail->next;
return dummy.next;
```

**Worked example:** remove all 6s from `6→1→6→2` → `dummy→6→1→6→2`; skip nodes with val 6 → `1→2`.

### Pattern 3: In-place reversal (three pointers)

**When to use:** reverse whole list, reverse a sub-range, palindrome check, reorder list, k-group reverse.

```cpp
ListNode* prev = nullptr; ListNode* cur = head;
while (cur) {
    ListNode* nxt = cur->next;  // save
    cur->next = prev;           // reverse the link
    prev = cur;                 // advance prev
    cur = nxt;                  // advance cur
}
return prev;                    // new head
```

**Worked example:** `1→2→3` → `3→2→1`.

### Pattern 4: Fast & slow pointers

**When to use:** middle of list, cycle detection, cycle start, happy number, palindrome (find middle).

```cpp
ListNode *slow = head, *fast = head;
while (fast && fast->next) {
    slow = slow->next;          // 1 step
    fast = fast->next->next;    // 2 steps
    if (slow == fast) { /* cycle */ }
}
// no cycle: slow is the middle (second middle for even length)
```

**Worked example:** `1→2→3→4→5` → slow stops at 3.

### Pattern 5: Gap of k between two pointers

**When to use:** k-th node from the end, remove n-th from end, rotate list.

```cpp
ListNode *fast = head, *slow = head;
for (int i = 0; i < k; i++) fast = fast->next;   // fast is k ahead
while (fast) { fast = fast->next; slow = slow->next; }
// slow is the k-th node from the end
```

**Worked example:** `1→2→3→4→5`, k = 2 → slow = 4.

## Common Pitfalls

- **Null dereference:** check `cur` / `cur->next` before using `->`. In fast/slow loops check
  `fast && fast->next`.
- **Losing the rest of the list** by overwriting `next` before saving it.
- **Forgetting to update the head** when the head itself changes (use a dummy node).
- **Off-by-one in gap pointers** — decide whether `slow` should stop *at* or *before* the target node.
- **Cycles created by mistake** — e.g., forgetting to set the new tail's `next = nullptr`.
- **Memory leaks** in real C++: deleted nodes should be `delete`d (LeetCode doesn't care, interviews might).
- **Recursion depth** — recursive solutions on 10⁵ nodes may overflow the stack.

## Problems in this Topic

- [Reverse Linked List](./problems/01-reverse-linked-list/) – prev / cur / next rewiring, one pass.
- [Linked List Cycle](./problems/02-linked-list-cycle/) – Floyd's fast & slow pointers meet inside a cycle.
- [Merge Two Sorted Lists](./problems/03-merge-two-sorted-lists/) – dummy node + always attach the smaller head.
- [Middle of the Linked List](./problems/04-middle-of-linked-list/) – slow moves 1, fast moves 2.
- [Remove Nth Node From End of List](./problems/05-remove-nth-node-from-end/) – dummy + gap of n between pointers.

## Checklist

- [ ] I can define a `ListNode` and build/print a list from a vector.
- [ ] I can reverse a linked list iteratively and recursively.
- [ ] I can use a dummy node to avoid head special-cases.
- [ ] I can find the middle and detect a cycle with fast & slow pointers, and explain why they meet.
- [ ] I can find the k-th node from the end in one pass.
- [ ] I can merge two sorted lists and explain why it's O(n + m) time, O(1) space.
- [ ] I can state the complexity of every basic linked-list operation versus arrays.
