// #71 Reverse a linked list
// Approach: iterative three-pointer reversal (prev, cur, nxt): flip one link per step.
//           A recursive version is included for comparison.
// Time: O(n)   Space: O(1) iterative, O(n) recursive (call stack)
public class Solution {
    static class ListNode {
        int val;
        ListNode next;
        ListNode(int x) { val = x; }
    }

    static ListNode reverseList(ListNode head) {
        ListNode prev = null;
        ListNode cur = head;
        while (cur != null) {
            ListNode nxt = cur.next;   // save the rest before we break the link
            cur.next = prev;           // flip this link
            prev = cur;
            cur = nxt;
        }
        return prev;                   // old tail is the new head
    }

    static ListNode reverseRecursive(ListNode head) {
        if (head == null || head.next == null) return head;
        ListNode newHead = reverseRecursive(head.next);
        head.next.next = head;         // the node after head now points back to head
        head.next = null;              // head becomes the tail of the reversed part
        return newHead;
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
        ListNode a = reverseList(build(1, 2, 3, 4, 5));
        System.out.println("expected 5 -> 4 -> 3 -> 2 -> 1 vs got " + toStr(a));
        ListNode b = reverseRecursive(build(1, 2));
        System.out.println("expected 2 -> 1 vs got " + toStr(b));
        ListNode c = reverseList(build());
        System.out.println("expected (empty) vs got " + toStr(c));
    }
}
