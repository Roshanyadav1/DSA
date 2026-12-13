// #169 Serialize and deserialize a tree
// Approach: preorder with '#' null markers, comma-separated. Null markers make
//           a single traversal unambiguous; deserialize reads tokens in the same order.
// Time: O(n) both ways   Space: O(n) string, O(h) recursion
import java.util.*;
import java.util.stream.Collectors;

public class Solution {
    static class TreeNode {
        int val;
        TreeNode left, right;

        TreeNode(int x) {
            val = x;
        }
    }

    static final Integer N = null; // marks a missing child in level-order input

    // Build a tree from LeetCode-style level order ([3,9,20,null,null,15,7]).
    static TreeNode build(Integer... a) {
        if (a.length == 0 || a[0] == null) return null;
        TreeNode root = new TreeNode(a[0]);
        Queue<TreeNode> q = new ArrayDeque<>();
        q.add(root);
        int i = 1;
        while (!q.isEmpty() && i < a.length) {
            TreeNode cur = q.poll();
            if (i < a.length && a[i] != null) { cur.left = new TreeNode(a[i]); q.add(cur.left); }
            i++;
            if (i < a.length && a[i] != null) { cur.right = new TreeNode(a[i]); q.add(cur.right); }
            i++;
        }
        return root;
    }

    static void ser(TreeNode n, StringBuilder out) {
        if (n == null) { out.append("#,"); return; }   // marker for a missing child
        out.append(n.val).append(',');
        ser(n.left, out);
        ser(n.right, out);
    }

    // idx[0] is the shared read position (Java has no reference parameters).
    static TreeNode des(String[] tok, int[] idx) {
        String t = tok[idx[0]++];                       // consume the next token
        if (t.equals("#")) return null;
        TreeNode n = new TreeNode(Integer.parseInt(t)); // parseInt handles negatives / multi-digit
        n.left = des(tok, idx);                         // same order as serialize: left, then right
        n.right = des(tok, idx);
        return n;
    }

    static String serialize(TreeNode root) {
        StringBuilder out = new StringBuilder();
        ser(root, out);
        return out.toString();
    }

    static TreeNode deserialize(String data) {
        // split drops trailing empty strings, matching getline-based tokenizing in C++
        String[] tok = data.split(",");
        return des(tok, new int[]{0});
    }

    public static void main(String[] args) {
        /*
                1
               / \
              2   3
                 / \
                4   5
        */
        TreeNode root = build(1, 2, 3, N, N, 4, 5);
        String s = serialize(root);
        System.out.println("expected 1,2,#,#,3,4,#,#,5,#,#, vs got " + s);
        String again = serialize(deserialize(s));            // round trip
        System.out.println("round trip equal: expected true vs got " + again.equals(s));

        TreeNode neg = build(-12, N, 345);                   // negative + multi-digit values
        System.out.println("expected -12,#,345,#,#, vs got " + serialize(deserialize(serialize(neg))));
        System.out.println("empty: expected #, vs got " + serialize(deserialize("#,")));
    }
}
