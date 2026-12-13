// #73 Find middle of linked list
// Approach: slow/fast pointers. When fast reaches the end, slow has covered half the distance.
//           For even length this returns the SECOND middle (LeetCode 876 convention).
// Time: O(n)   Space: O(1)
public class Solution {
    static class ListNode {
        int val;
        ListNode next;
        ListNode(int x) { val = x; }
    }

    static ListNode middleNode(ListNode head) {
        ListNode slow = head;
        ListNode fast = head;
        while (fast != null && fast.next != null) {   // use (fast.next != null && fast.next.next != null) for the FIRST middle
            slow = slow.next;
            fast = fast.next.next;
        }
        return slow;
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
        System.out.println("expected 3 vs got " + middleNode(a).val);
        ListNode b = build(1, 2, 3, 4, 5, 6);
        System.out.println("expected 4 vs got " + middleNode(b).val);
        ListNode c = build(7);
        System.out.println("expected 7 vs got " + middleNode(c).val);
    }
}
