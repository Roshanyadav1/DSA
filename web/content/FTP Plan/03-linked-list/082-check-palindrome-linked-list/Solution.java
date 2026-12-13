// #82 Check palindrome linked list
// Approach: find the middle (slow/fast), reverse the second half, compare it with the
//           first half node by node, then reverse it back to restore the input.
// Time: O(n)   Space: O(1)
public class Solution {
    static class ListNode {
        int val;
        ListNode next;
        ListNode(int x) { val = x; }
    }

    static ListNode reverseList(ListNode head) {
        ListNode prev = null;
        while (head != null) {
            ListNode nxt = head.next;
            head.next = prev;
            prev = head;
            head = nxt;
        }
        return prev;
    }

    static boolean isPalindrome(ListNode head) {
        if (head == null || head.next == null) return true;
        // 1. slow stops at the END of the first half (first middle for even length)
        ListNode slow = head;
        ListNode fast = head;
        while (fast.next != null && fast.next.next != null) {
            slow = slow.next;
            fast = fast.next.next;
        }
        // 2. reverse the second half
        ListNode second = reverseList(slow.next);
        // 3. compare; the second half is never longer than the first
        boolean ok = true;
        for (ListNode p = head, q = second; q != null; p = p.next, q = q.next) {
            if (p.val != q.val) { ok = false; break; }
        }
        // 4. restore the original list
        slow.next = reverseList(second);
        return ok;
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
        ListNode a = build(1, 2, 2, 1);
        System.out.println("expected true vs got " + isPalindrome(a));
        ListNode b = build(1, 2, 3, 2, 1);
        System.out.println("expected true vs got " + isPalindrome(b));
        ListNode c = build(1, 2);
        System.out.println("expected false vs got " + isPalindrome(c));
    }
}
