// #79 Add two numbers represented by linked lists
// Approach: digits are stored in REVERSE order (ones digit first), so we can add column by
//           column exactly like on paper, carrying into the next node.
// Time: O(max(m, n))   Space: O(max(m, n)) for the result list (O(1) extra)
public class Solution {
    static class ListNode {
        int val;
        ListNode next;
        ListNode(int x) { val = x; }
    }

    static ListNode addTwoNumbers(ListNode l1, ListNode l2) {
        ListNode dummy = new ListNode(0);
        ListNode tail = dummy;
        int carry = 0;
        while (l1 != null || l2 != null || carry != 0) {   // keep going while a final carry remains
            int sum = carry;
            if (l1 != null) { sum += l1.val; l1 = l1.next; }
            if (l2 != null) { sum += l2.val; l2 = l2.next; }
            carry = sum / 10;
            tail.next = new ListNode(sum % 10);            // one digit per node
            tail = tail.next;
        }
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
        // 342 + 465 = 807
        ListNode s1 = addTwoNumbers(build(2, 4, 3), build(5, 6, 4));
        System.out.println("expected 7 -> 0 -> 8 vs got " + toStr(s1));

        // 999 + 1 = 1000 (final carry creates a new node)
        ListNode s2 = addTwoNumbers(build(9, 9, 9), build(1));
        System.out.println("expected 0 -> 0 -> 0 -> 1 vs got " + toStr(s2));
    }
}
