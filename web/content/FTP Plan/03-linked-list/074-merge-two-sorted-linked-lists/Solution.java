// #74 Merge two sorted linked lists
// Approach: dummy head + tail pointer. Repeatedly splice the smaller front node,
//           then attach whatever remains of the non-empty list.
// Time: O(n + m)   Space: O(1) (nodes are re-linked, not copied)
public class Solution {
    static class ListNode {
        int val;
        ListNode next;
        ListNode(int x) { val = x; }
    }

    static ListNode mergeTwoLists(ListNode a, ListNode b) {
        ListNode dummy = new ListNode(0);   // dummy avoids a special case for the first node
        ListNode tail = dummy;
        while (a != null && b != null) {
            if (a.val <= b.val) { tail.next = a; a = a.next; }   // <= keeps it stable
            else                { tail.next = b; b = b.next; }
            tail = tail.next;
        }
        tail.next = (a != null) ? a : b;    // one list is exhausted; append the other in one go
        return dummy.next;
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

    public static void main(String[] args) {
        ListNode m1 = mergeTwoLists(build(1, 2, 4), build(1, 3, 4));
        System.out.println("expected 1 -> 1 -> 2 -> 3 -> 4 -> 4 vs got " + toStr(m1));
        ListNode m2 = mergeTwoLists(build(), build(0));
        System.out.println("expected 0 vs got " + toStr(m2));
    }
}
