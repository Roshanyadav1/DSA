// #76 Delete node without head pointer
// Approach: we cannot reach the previous node, so instead of deleting THIS node we
//           copy the next node's value into it and unlink the next node.
//           Precondition: the given node is not the tail.
// Time: O(1)   Space: O(1)
public class Solution {
    static class ListNode {
        int val;
        ListNode next;
        ListNode(int x) { val = x; }
    }

    static void deleteNode(ListNode node) {
        ListNode victim = node.next;   // the node we will physically remove
        node.val = victim.val;         // take over its value...
        node.next = victim.next;       // ...and its link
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
        ListNode a = build(4, 5, 1, 9);
        deleteNode(a.next);                          // we are handed only the node with value 5
        System.out.println("expected 4 -> 1 -> 9 vs got " + toStr(a));

        ListNode b = build(4, 5, 1, 9);
        deleteNode(b.next.next);                     // node with value 1
        System.out.println("expected 4 -> 5 -> 9 vs got " + toStr(b));
    }
}
