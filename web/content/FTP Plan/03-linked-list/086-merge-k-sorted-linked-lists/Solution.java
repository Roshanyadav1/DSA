// #86 Merge K sorted linked lists
// Approach: min-heap holding the current head of each list. Pop the smallest, append it,
//           push its successor. (Divide-and-conquer pairwise merging is shown as an alternative.)
// Time: O(N log k), N = total nodes, k = number of lists   Space: O(k) heap
import java.util.PriorityQueue;

public class Solution {
    static class ListNode {
        int val;
        ListNode next;
        ListNode(int x) { val = x; }
    }

    static ListNode mergeKLists(ListNode[] lists) {
        // min-heap ordered by node value
        PriorityQueue<ListNode> pq = new PriorityQueue<>((a, b) -> Integer.compare(a.val, b.val));
        for (ListNode h : lists) if (h != null) pq.add(h);   // skip empty lists

        ListNode dummy = new ListNode(0);
        ListNode tail = dummy;
        while (!pq.isEmpty()) {
            ListNode node = pq.poll();
            tail.next = node;
            tail = node;
            if (node.next != null) pq.add(node.next);        // its successor competes next
        }
        tail.next = null;
        return dummy.next;
    }

    // Alternative: merge lists in pairs, like merge sort. Also O(N log k), no heap needed.
    static ListNode mergeTwo(ListNode a, ListNode b) {
        ListNode dummy = new ListNode(0);
        ListNode t = dummy;
        while (a != null && b != null) {
            if (a.val <= b.val) { t.next = a; a = a.next; }
            else                { t.next = b; b = b.next; }
            t = t.next;
        }
        t.next = (a != null) ? a : b;
        return dummy.next;
    }

    static ListNode mergeKDivide(ListNode[] input) {
        if (input.length == 0) return null;
        ListNode[] lists = input.clone();   // C++ took the vector by value; keep the caller's array intact
        for (int step = 1; step < lists.length; step *= 2)
            for (int i = 0; i + step < lists.length; i += 2 * step)
                lists[i] = mergeTwo(lists[i], lists[i + step]);
        return lists[0];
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
        ListNode[] lists = {build(1, 4, 5), build(1, 3, 4), build(2, 6)};
        ListNode r1 = mergeKLists(lists);
        System.out.println("expected 1 -> 1 -> 2 -> 3 -> 4 -> 4 -> 5 -> 6 vs got " + toStr(r1));

        ListNode r2 = mergeKDivide(new ListNode[]{build(1, 4, 5), build(1, 3, 4), build(2, 6)});
        System.out.println("expected 1 -> 1 -> 2 -> 3 -> 4 -> 4 -> 5 -> 6 vs got " + toStr(r2) + " (divide & conquer)");

        ListNode[] none = {null, null};
        System.out.println("expected (empty) vs got " + toStr(mergeKLists(none)));
    }
}
