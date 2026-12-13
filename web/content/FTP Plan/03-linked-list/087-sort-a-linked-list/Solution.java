// #87 Sort a linked list (Merge Sort)
// Approach: top-down merge sort. Split at the middle with slow/fast pointers, sort each half
//           recursively, merge the two sorted halves. Linked lists need no extra array to merge.
// Time: O(n log n)   Space: O(log n) recursion stack
public class Solution {
    static class ListNode {
        int val;
        ListNode next;
        ListNode(int x) { val = x; }
    }

    static ListNode merge(ListNode a, ListNode b) {
        ListNode dummy = new ListNode(0);
        ListNode t = dummy;
        while (a != null && b != null) {
            if (a.val <= b.val) { t.next = a; a = a.next; }
            else                { t.next = b; b = b.next; }
            t = t.next;
        }
        t.next = (a != null) ? a : b;
        return dummy.next;
    }

    static ListNode sortList(ListNode head) {
        if (head == null || head.next == null) return head;   // 0 or 1 node is sorted
        // slow ends at the FIRST middle so a 2-node list splits into 1 + 1 (no infinite recursion)
        ListNode slow = head;
        ListNode fast = head.next;
        while (fast != null && fast.next != null) { slow = slow.next; fast = fast.next.next; }
        ListNode right = slow.next;
        slow.next = null;                                     // cut into two halves
        return merge(sortList(head), sortList(right));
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
        ListNode a = sortList(build(4, 2, 1, 3));
        System.out.println("expected 1 -> 2 -> 3 -> 4 vs got " + toStr(a));
        ListNode b = sortList(build(-1, 5, 3, 4, 0));
        System.out.println("expected -1 -> 0 -> 3 -> 4 -> 5 vs got " + toStr(b));
    }
}
