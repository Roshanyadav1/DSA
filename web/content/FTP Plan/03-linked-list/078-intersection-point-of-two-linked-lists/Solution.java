// #78 Intersection point of two linked lists
// Approach: two pointers pA, pB. When one reaches the end, redirect it to the OTHER list's head.
//           Both then walk lenA + lenB nodes, so they arrive at the intersection together
//           (or both reach null together if there is none).
// Time: O(m + n)   Space: O(1)
public class Solution {
    static class ListNode {
        int val;
        ListNode next;
        ListNode(int x) { val = x; }
    }

    static ListNode getIntersectionNode(ListNode headA, ListNode headB) {
        ListNode pA = headA;
        ListNode pB = headB;
        while (pA != pB) {                           // reference equality, not value equality
            pA = (pA != null) ? pA.next : headB;     // end of A -> jump to B
            pB = (pB != null) ? pB.next : headA;     // end of B -> jump to A
        }
        return pA;                                   // intersection node or null
    }

    // ---------- demo helpers ----------
    static ListNode build(int... v) {
        ListNode dummy = new ListNode(0);
        ListNode tail = dummy;
        for (int x : v) { tail.next = new ListNode(x); tail = tail.next; }
        return dummy.next;
    }

    static String toStr(ListNode h) {
        if (h == null) return "(empty)";
        StringBuilder s = new StringBuilder();
        for (; h != null; h = h.next) s.append(h.val).append(h.next != null ? " -> " : "");
        return s.toString();
    }

    static ListNode lastNode(ListNode h) { while (h.next != null) h = h.next; return h; }

    public static void main(String[] args) {
        // A:      4 -> 1 --+
        //                  +--> 8 -> 4 -> 5   (shared tail)
        // B: 5 -> 6 -> 1 --+
        ListNode common = build(8, 4, 5);
        ListNode a = build(4, 1);
        ListNode b = build(5, 6, 1);
        lastNode(a).next = common;
        lastNode(b).next = common;
        ListNode x = getIntersectionNode(a, b);
        System.out.println("expected 8 vs got " + (x != null ? String.valueOf(x.val) : "null"));

        // No intersection: 2 -> 6 -> 4 and 1 -> 5
        ListNode c = build(2, 6, 4);
        ListNode d = build(1, 5);
        ListNode y = getIntersectionNode(c, d);
        System.out.println("expected null vs got " + (y != null ? String.valueOf(y.val) : "null"));
    }
}
