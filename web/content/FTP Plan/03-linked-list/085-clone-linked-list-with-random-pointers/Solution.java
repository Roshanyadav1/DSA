// #85 Clone linked list with random pointers
// Approach: interleaving trick (no hash map).
//   1. Insert each copy right after its original: A -> A' -> B -> B' ...
//   2. copy.random = original.random.next  (the copy of the random target sits right after it)
//   3. Unweave the two lists, restoring the original.
// Time: O(n)   Space: O(1) extra (besides the output)
import java.util.ArrayList;
import java.util.List;

public class Solution {
    static class Node {
        int val;
        Node next;
        Node random;
        Node(int x) { val = x; }
    }

    static Node copyRandomList(Node head) {
        if (head == null) return null;
        // 1. interleave copies
        for (Node cur = head; cur != null; cur = cur.next.next) {
            Node copy = new Node(cur.val);
            copy.next = cur.next;
            cur.next = copy;
        }
        // 2. set random pointers of copies
        for (Node cur = head; cur != null; cur = cur.next.next)
            cur.next.random = (cur.random != null) ? cur.random.next : null;
        // 3. separate the lists
        Node copyHead = head.next;
        for (Node cur = head; cur != null; cur = cur.next) {
            Node copy = cur.next;
            cur.next = copy.next;                                          // restore original link
            copy.next = (copy.next != null) ? copy.next.next : null;       // link copy to next copy
        }
        return copyHead;
    }

    // Print as [val,randomIndex] pairs (null when random is null).
    static String toStr(Node head) {
        List<Node> nodes = new ArrayList<>();
        for (Node p = head; p != null; p = p.next) nodes.add(p);
        StringBuilder s = new StringBuilder();
        for (Node p : nodes) {
            String r = "null";
            if (p.random != null) {
                // indexOf would use equals(); Node does not override it, so this is identity
                r = String.valueOf(nodes.indexOf(p.random));
            }
            s.append("[").append(p.val).append(",").append(r).append("]");
        }
        return s.toString();
    }

    public static void main(String[] args) {
        // [[7,null],[13,0],[11,4],[10,2],[1,0]]
        int[] vals = {7, 13, 11, 10, 1};
        int[] rnd  = {-1, 0, 4, 2, 0};
        List<Node> nodes = new ArrayList<>();
        for (int v : vals) nodes.add(new Node(v));
        for (int i = 0; i + 1 < nodes.size(); i++) nodes.get(i).next = nodes.get(i + 1);
        for (int i = 0; i < nodes.size(); i++) if (rnd[i] >= 0) nodes.get(i).random = nodes.get(rnd[i]);

        Node clone = copyRandomList(nodes.get(0));
        System.out.println("expected [7,null][13,0][11,4][10,2][1,0] vs got " + toStr(clone));
        System.out.println("original intact: " + toStr(nodes.get(0)));

        boolean independent = true;                    // no clone node may be an original node
        for (Node p = clone; p != null; p = p.next)
            if (nodes.contains(p)) independent = false;
        System.out.println("expected deep copy: true vs got " + independent);
    }
}
