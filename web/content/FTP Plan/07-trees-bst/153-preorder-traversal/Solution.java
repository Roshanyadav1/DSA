// #153 Preorder traversal
// Approach: Node -> Left -> Right. Recursive version plus an iterative stack
//           version (push right before left so left is popped first).
// Time: O(n)   Space: O(h)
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

    static void preorderRec(TreeNode n, List<Integer> out) {
        if (n == null) return;
        out.add(n.val);   // visit before the subtrees
        preorderRec(n.left, out);
        preorderRec(n.right, out);
    }

    static List<Integer> preorderIter(TreeNode root) {
        List<Integer> res = new ArrayList<>();
        if (root == null) return res;
        Deque<TreeNode> st = new ArrayDeque<>();
        st.push(root);
        while (!st.isEmpty()) {
            TreeNode n = st.pop();
            res.add(n.val);
            if (n.right != null) st.push(n.right);  // pushed first -> popped later
            if (n.left != null) st.push(n.left);    // popped next (LIFO)
        }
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
        preorderRec(root, rec);
        System.out.println("expected [1,2,4,5,3,6] vs got " + show(rec) + " (recursive)");
        System.out.println("expected [1,2,4,5,3,6] vs got " + show(preorderIter(root)) + " (iterative)");
    }
}
