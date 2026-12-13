// #72 Detect cycle in linked list
// Approach: Floyd's tortoise and hare. slow moves 1 step, fast moves 2 steps.
//           If there is a cycle, fast laps slow and they meet; otherwise fast hits null.
// Time: O(n)   Space: O(1)
import java.util.ArrayList;
import java.util.List;

public class Solution {
    static class ListNode {
        int val;
        ListNode next;
        ListNode(int x) { val = x; }
    }

    static boolean hasCycle(ListNode head) {
        ListNode slow = head;
        ListNode fast = head;
        while (fast != null && fast.next != null) {   // fast needs two valid steps
            slow = slow.next;
            fast = fast.next.next;
            if (slow == fast) return true;            // pointers met inside the loop
        }
        return false;                                 // fast fell off the end -> no cycle
    }

    // Build a list from v; if pos >= 0, connect the tail back to the node at index pos.
    static ListNode build(int[] v, int pos) {
        List<ListNode> nodes = new ArrayList<>();
        for (int x : v) nodes.add(new ListNode(x));
        for (int i = 0; i + 1 < nodes.size(); i++) nodes.get(i).next = nodes.get(i + 1);
        if (pos >= 0 && !nodes.isEmpty()) nodes.get(nodes.size() - 1).next = nodes.get(pos);
        return nodes.isEmpty() ? null : nodes.get(0);
    }

    public static void main(String[] args) {
        ListNode a = build(new int[]{3, 2, 0, -4}, 1);   // tail -4 points back to 2
        System.out.println("expected true vs got " + hasCycle(a));

        ListNode b = build(new int[]{1, 2, 3}, -1);      // no cycle
        System.out.println("expected false vs got " + hasCycle(b));

        ListNode c = build(new int[]{1}, 0);             // single node pointing to itself
        System.out.println("expected true vs got " + hasCycle(c));
    }
}
