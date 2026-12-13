// #81 Rotate linked list
// Approach: rotating right by k moves the last (k % n) nodes to the front.
//           Find length n and the tail, close the list into a ring, walk to the new tail
//           (n - k%n - 1 steps from head), and cut the ring after it.
// Time: O(n)   Space: O(1)
public class Solution {
    static class ListNode {
        int val;
        ListNode next;
        ListNode(int x) { val = x; }
    }

    static ListNode rotateRight(ListNode head, int k) {
        if (head == null || head.next == null || k == 0) return head;
        int n = 1;
        ListNode tail = head;
        while (tail.next != null) { tail = tail.next; n++; }   // length and old tail
        k %= n;                                                // k can be much larger than n
        if (k == 0) return head;

        tail.next = head;                                      // make it a ring
        ListNode newTail = head;
        for (int i = 0; i < n - k - 1; i++) newTail = newTail.next;
        ListNode newHead = newTail.next;
        newTail.next = null;                                   // break the ring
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
        ListNode a = rotateRight(build(1, 2, 3, 4, 5), 2);
        System.out.println("expected 4 -> 5 -> 1 -> 2 -> 3 vs got " + toStr(a));
        ListNode b = rotateRight(build(0, 1, 2), 4);   // 4 % 3 = 1
        System.out.println("expected 2 -> 0 -> 1 vs got " + toStr(b));
    }
}
