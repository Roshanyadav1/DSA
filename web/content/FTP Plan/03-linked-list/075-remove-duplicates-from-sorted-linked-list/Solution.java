// #75 Remove duplicates from sorted linked list
// Approach: the list is sorted, so duplicates are adjacent. Walk with one pointer;
//           while the next node has the same value, unlink it.
// Time: O(n)   Space: O(1)
public class Solution {
    static class ListNode {
        int val;
        ListNode next;
        ListNode(int x) { val = x; }
    }

    static ListNode deleteDuplicates(ListNode head) {
        ListNode cur = head;
        while (cur != null && cur.next != null) {
            if (cur.next.val == cur.val) {
                cur.next = cur.next.next;   // skip the duplicate (GC reclaims it)
                // do NOT advance cur: the new next may be another duplicate
            } else {
                cur = cur.next;
            }
        }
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
        ListNode a = deleteDuplicates(build(1, 1, 2, 3, 3, 3));
        System.out.println("expected 1 -> 2 -> 3 vs got " + toStr(a));
        ListNode b = deleteDuplicates(build(5, 5, 5));
        System.out.println("expected 5 vs got " + toStr(b));
        ListNode c = deleteDuplicates(build());
        System.out.println("expected (empty) vs got " + toStr(c));
    }
}
