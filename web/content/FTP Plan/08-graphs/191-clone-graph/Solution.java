// #191 Clone graph
// Approach: BFS over the original with a map original -> clone; the map is both the visited set
//           and the lookup used to wire up neighbour pointers.
// Time: O(V + E)   Space: O(V)
import java.util.*;

public class Solution {
    static class Node {
        int val;
        List<Node> neighbors = new ArrayList<>();

        Node(int v) { val = v; }
    }

    static Node cloneGraph(Node node) {
        if (node == null) return null;
        Map<Node, Node> copies = new HashMap<>();
        copies.put(node, new Node(node.val));
        Deque<Node> q = new ArrayDeque<>();
        q.add(node);
        while (!q.isEmpty()) {
            Node u = q.poll();
            for (Node v : u.neighbors) {
                if (!copies.containsKey(v)) {                  // first time seeing v: make its clone
                    copies.put(v, new Node(v.val));
                    q.add(v);
                }
                copies.get(u).neighbors.add(copies.get(v));    // wire clone(u) -> clone(v)
            }
        }
        return copies.get(node);
    }

    // Serialize as adjacency list ordered by val, and collect node identities in `seen`
    static String serialize(Node start, Set<Node> seen) {
        Map<Integer, Node> byVal = new TreeMap<>();
        Deque<Node> q = new ArrayDeque<>();
        q.add(start);
        seen.add(start);
        while (!q.isEmpty()) {
            Node u = q.poll();
            byVal.put(u.val, u);
            for (Node v : u.neighbors) if (seen.add(v)) q.add(v);
        }
        StringBuilder s = new StringBuilder("[");
        boolean first = true;
        for (Node u : byVal.values()) {
            s.append(first ? "[" : ",[");
            first = false;
            for (int i = 0; i < u.neighbors.size(); i++) s.append(i > 0 ? "," : "").append(u.neighbors.get(i).val);
            s.append("]");
        }
        return s.append("]").toString();
    }

    public static void main(String[] args) {
        Node[] n = new Node[5];
        for (int i = 1; i <= 4; i++) n[i] = new Node(i);
        n[1].neighbors = new ArrayList<>(List.of(n[2], n[4]));
        n[2].neighbors = new ArrayList<>(List.of(n[1], n[3]));
        n[3].neighbors = new ArrayList<>(List.of(n[2], n[4]));
        n[4].neighbors = new ArrayList<>(List.of(n[1], n[3]));

        Node c = cloneGraph(n[1]);
        // Node does not override equals/hashCode, so these sets compare by identity
        Set<Node> origSeen = new HashSet<>(), cloneSeen = new HashSet<>();
        String a = serialize(n[1], origSeen), b = serialize(c, cloneSeen);
        boolean disjoint = true;
        for (Node p : cloneSeen) if (origSeen.contains(p)) disjoint = false;   // no shared references
        System.out.println("expected " + a + " vs got " + b);
        System.out.println("deep copy (no shared nodes): expected true vs got " + disjoint);
        System.out.println("null input: expected true vs got " + (cloneGraph(null) == null));
    }
}
