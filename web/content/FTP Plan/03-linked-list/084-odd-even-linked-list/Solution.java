// #84 Odd-Even linked list
// Approach: group nodes by POSITION (1st, 3rd, 5th... then 2nd, 4th...). Keep two chains,
//           odd and even, weaving through the list; finally attach the even chain after odd.
// Time: O(n)   Space: O(1)
public class Solution {
    static class ListNode {
        int val;
        ListNode next;
        ListNode(int x) { val = x; }
    }

    static ListNode oddEvenList(ListNode head) {
        if (head == null) return head;
        ListNode odd = head;
        ListNode even = head.next;
        ListNode evenHead = even;               // remember where the even chain starts
        while (even != null && even.next != null) {
            odd.next = even.next;               // next odd is after the current even
            odd = odd.next;
            even.next = odd.next;               // next even is after the new odd
            even = even.next;
        }
        odd.next = evenHead;                    // stitch: odds then evens
        return head;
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
        ListNode a = oddEvenList(build(1, 2, 3, 4, 5));
        System.out.println("expected 1 -> 3 -> 5 -> 2 -> 4 vs got " + toStr(a));
        ListNode b = oddEvenList(build(2, 1, 3, 5, 6, 4, 7));
        System.out.println("expected 2 -> 3 -> 6 -> 7 -> 1 -> 5 -> 4 vs got " + toStr(b));
    }
}
