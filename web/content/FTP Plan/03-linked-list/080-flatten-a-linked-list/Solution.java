// #80 Flatten a linked list
// Approach: every "next" node heads a sorted vertical "bottom" list. Flatten recursively from
//           the right: flatten(head.next) is one sorted bottom-list, then merge head's
//           bottom-list into it (same as merging two sorted lists).
// Time: O(N * k) where N = total nodes, k = number of vertical lists
// Space: O(k) recursion stack
public class Solution {
    static class Node {
        int data;
        Node next;     // to the head of the next vertical list
        Node bottom;   // down the current vertical list
        Node(int x) { data = x; }
    }

    // Merge two sorted lists linked through 'bottom'.
    static Node mergeBottom(Node a, Node b) {
        Node dummy = new Node(0);
        Node tail = dummy;
        while (a != null && b != null) {
            if (a.data <= b.data) { tail.bottom = a; a = a.bottom; }
            else                  { tail.bottom = b; b = b.bottom; }
            tail = tail.bottom;
            tail.next = null;                  // result uses only bottom pointers
        }
        tail.bottom = (a != null) ? a : b;
        for (Node p = tail.bottom; p != null; p = p.bottom) p.next = null;   // clear leftover next links
        return dummy.bottom;
    }

    static Node flatten(Node root) {
        if (root == null || root.next == null) return root;   // zero or one vertical list: already flat
        Node rest = flatten(root.next);                       // right side becomes one sorted list
        return mergeBottom(root, rest);
    }

    // Build one vertical list from values, linked via bottom.
    static Node column(int... v) {
        Node dummy = new Node(0);
        Node t = dummy;
        for (int x : v) { t.bottom = new Node(x); t = t.bottom; }
        return dummy.bottom;
    }

    static String toStr(Node h) {
        StringBuilder s = new StringBuilder();
        for (; h != null; h = h.bottom) s.append(h.data).append(h.bottom != null ? " -> " : "");
        return s.toString();
    }

    public static void main(String[] args) {
        // 5 -> 10 -> 19 -> 28
        // |    |     |     |
        // 7    20    22    35
        // |          |     |
        // 8          50    40
        // |                |
        // 30               45
        Node c1 = column(5, 7, 8, 30);
        Node c2 = column(10, 20);
        Node c3 = column(19, 22, 50);
        Node c4 = column(28, 35, 40, 45);
        c1.next = c2; c2.next = c3; c3.next = c4;

        Node flat = flatten(c1);
        System.out.println("expected 5 -> 7 -> 8 -> 10 -> 19 -> 20 -> 22 -> 28 -> 30 -> 35 -> 40 -> 45 -> 50\n"
                + "     got " + toStr(flat));
    }
}
