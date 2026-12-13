// #89 Detect and remove loop
// Approach: Floyd's algorithm in three phases.
//   1. slow (1 step) and fast (2 steps) meet somewhere inside the loop, if one exists.
//   2. Reset slow to head; move both 1 step at a time: they meet at the loop START.
//      (distance head->start equals distance meet->start going around the loop)
//   3. Walk from the start around the loop to the node whose next is the start; set its next to null.
// Time: O(n)   Space: O(1)
import java.util.ArrayList;
import java.util.List;

public class Solution {
    static class ListNode {
        int val;
        ListNode next;
        ListNode(int x) { val = x; }
    }

    // Returns true if a loop was found (and removed).
    static boolean removeLoop(ListNode head) {
        ListNode slow = head;
        ListNode fast = head;
        boolean found = false;
        while (fast != null && fast.next != null) {
            slow = slow.next;
            fast = fast.next.next;
            if (slow == fast) { found = true; break; }
        }
        if (!found) return false;

        slow = head;
        while (slow != fast) { slow = slow.next; fast = fast.next; }   // both land on loop start
        ListNode start = slow;

        ListNode last = start;
        while (last.next != start) last = last.next;   // last node of the loop
        last.next = null;                              // break the loop
        return true;
    }

    static String toStr(ListNode h) {          // safe only after the loop is removed
        if (h == null) return "(empty)";
        StringBuilder s = new StringBuilder();
        for (; h != null; h = h.next) s.append(h.val).append(h.next != null ? " -> " : "");
        return s.toString();
    }

    // Build list; tail connects back to index pos (pos = -1: no loop).
    static ListNode build(int[] v, int pos) {
        List<ListNode> nodes = new ArrayList<>();
        for (int x : v) nodes.add(new ListNode(x));
        for (int i = 0; i + 1 < nodes.size(); i++) nodes.get(i).next = nodes.get(i + 1);
        if (pos >= 0) nodes.get(nodes.size() - 1).next = nodes.get(pos);
        return nodes.get(0);
    }

    public static void main(String[] args) {
        ListNode a = build(new int[]{1, 3, 4, 2}, 1);    // 2 -> back to 3
        boolean r1 = removeLoop(a);
        System.out.println("expected true, 1 -> 3 -> 4 -> 2 vs got " + r1 + ", " + toStr(a));

        ListNode b = build(new int[]{1, 2, 3}, 0);       // whole list is a loop (start = head)
        boolean r2 = removeLoop(b);
        System.out.println("expected true, 1 -> 2 -> 3 vs got " + r2 + ", " + toStr(b));

        ListNode c = build(new int[]{1, 8, 3, 4}, -1);   // no loop
        boolean r3 = removeLoop(c);
        System.out.println("expected false, 1 -> 8 -> 3 -> 4 vs got " + r3 + ", " + toStr(c));
    }
}
