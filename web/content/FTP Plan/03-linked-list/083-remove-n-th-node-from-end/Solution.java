// #83 Remove N-th node from end
// Approach: dummy node + two pointers with a gap of n. Move fast n+1 steps ahead of slow
//           (both starting at dummy); when fast is null, slow is just BEFORE the target.
// Time: O(L) one pass   Space: O(1)
public class Solution {
    static class ListNode {
        int val;
        ListNode next;
        ListNode(int x) { val = x; }
    }

    static ListNode removeNthFromEnd(ListNode head, int n) {
        ListNode dummy = new ListNode(0);
        dummy.next = head;                       // dummy handles "remove the head" uniformly
        ListNode fast = dummy;
        ListNode slow = dummy;
        for (int i = 0; i <= n; i++) fast = fast.next;   // gap of n+1 nodes
        while (fast != null) { fast = fast.next; slow = slow.next; }
        slow.next = slow.next.next;              // unlink the target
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
        ListNode a = removeNthFromEnd(build(1, 2, 3, 4, 5), 2);
        System.out.println("expected 1 -> 2 -> 3 -> 5 vs got " + toStr(a));
        ListNode b = removeNthFromEnd(build(1), 1);
        System.out.println("expected (empty) vs got " + toStr(b));
        ListNode c = removeNthFromEnd(build(1, 2), 2);   // remove the head
        System.out.println("expected 2 vs got " + toStr(c));
    }
}
