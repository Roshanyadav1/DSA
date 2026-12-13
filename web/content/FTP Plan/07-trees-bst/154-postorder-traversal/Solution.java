// #154 Postorder traversal
// Approach: Left -> Right -> Node. Recursive version plus the iterative
//           "Node-Right-Left preorder, then reverse" trick.
// Time: O(n)   Space: O(h) stack (+ O(n) output)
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

    static String show(List<Integer> v) {
        return v.stream().map(String::valueOf).collect(Collectors.joining(",", "[", "]"));
    }

    static void postorderRec(TreeNode n, List<Integer> out) {
        if (n == null) return;
        postorderRec(n.left, out);
        postorderRec(n.right, out);
        out.add(n.val);   // visit after both subtrees
    }

    static List<Integer> postorderIter(TreeNode root) {
        List<Integer> res = new ArrayList<>();
        if (root == null) return res;
        Deque<TreeNode> st = new ArrayDeque<>();
        st.push(root);
        while (!st.isEmpty()) {
            TreeNode n = st.pop();
            res.add(n.val);                          // builds Node-Right-Left order
            if (n.left != null) st.push(n.left);     // left pushed first -> popped after right
            if (n.right != null) st.push(n.right);
        }
        Collections.reverse(res);                    // Node-Right-Left reversed = Left-Right-Node
        return res;
    }

    public static void main(String[] args) {
        /*
                 1
               /   \
              2     3
             / \     \
            4   5     6
        */
        TreeNode root = build(1, 2, 3, 4, 5, N, 6);
        List<Integer> rec = new ArrayList<>();
        postorderRec(root, rec);
        System.out.println("expected [4,5,2,6,3,1] vs got " + show(rec) + " (recursive)");
        System.out.println("expected [4,5,2,6,3,1] vs got " + show(postorderIter(root)) + " (iterative)");
    }
}
