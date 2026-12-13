// #88 Reverse nodes in k-group
// Approach: iterate group by group. groupPrev is the node before the current group.
//   1. Check that k nodes exist ahead (else leave the tail as is).
//   2. Reverse those k nodes in place (standard prev/cur reversal, prev starts at the node AFTER the group).
//   3. Reconnect: groupPrev -> new group head; the old group head is now the group's tail
//      and becomes groupPrev for the next round.
// Time: O(n)   Space: O(1)
public class Solution {
    static class ListNode {
        int val;
        ListNode next;
        ListNode(int x) { val = x; }
    }

    static ListNode reverseKGroup(ListNode head, int k) {
        ListNode dummy = new ListNode(0);
        dummy.next = head;
        ListNode groupPrev = dummy;
        while (true) {
            // find the k-th node of this group
            ListNode kth = groupPrev;
            for (int i = 0; i < k && kth != null; i++) kth = kth.next;
            if (kth == null) break;                  // fewer than k nodes left
            ListNode groupNext = kth.next;

            // reverse the group; the first node will point to groupNext
            ListNode prev = groupNext;
            ListNode cur = groupPrev.next;
            while (cur != groupNext) {
                ListNode nxt = cur.next;
                cur.next = prev;
                prev = cur;
                cur = nxt;
            }
            ListNode oldFirst = groupPrev.next;      // becomes the tail of this group
            groupPrev.next = kth;                    // kth is the new first node
            groupPrev = oldFirst;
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
        ListNode a = reverseKGroup(build(1, 2, 3, 4, 5), 2);
        System.out.println("expected 2 -> 1 -> 4 -> 3 -> 5 vs got " + toStr(a));
        ListNode b = reverseKGroup(build(1, 2, 3, 4, 5), 3);
        System.out.println("expected 3 -> 2 -> 1 -> 4 -> 5 vs got " + toStr(b));
    }
}
