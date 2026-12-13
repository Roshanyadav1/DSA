// #77 Find length of linked list
// Approach: walk from head to null, counting nodes. A recursive version is shown too:
//           length(head) = 0 if head is null, else 1 + length(head.next).
// Time: O(n)   Space: O(1) iterative, O(n) recursive (call stack)
public class Solution {
    static class ListNode {
        int val;
        ListNode next;
        ListNode(int x) { val = x; }
    }

    static int lengthIterative(ListNode head) {
        int count = 0;
        for (ListNode cur = head; cur != null; cur = cur.next) count++;
        return count;
    }

    static int lengthRecursive(ListNode head) {
        if (head == null) return 0;                    // empty list has length 0
        return 1 + lengthRecursive(head.next);         // this node + the rest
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
        ListNode a = build(1, 2, 3, 4, 5);
        System.out.println("expected 5 vs got " + lengthIterative(a) + " (iterative), "
                + lengthRecursive(a) + " (recursive)");
        ListNode b = build();
        System.out.println("expected 0 vs got " + lengthIterative(b) + " (iterative), "
                + lengthRecursive(b) + " (recursive)");
    }
}
