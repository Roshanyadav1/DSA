// #161 Lowest common ancestor (LCA)
// Approach: postorder search. Return the node if it is p or q; if p and q are
//           found in different subtrees, the current node is the LCA.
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

    // Locate the node holding value v (helper so the demo can pass node references).
    static TreeNode find(TreeNode root, int v) {
        if (root == null || root.val == v) return root;
        TreeNode l = find(root.left, v);
        return l != null ? l : find(root.right, v);
    }

    static TreeNode lca(TreeNode root, TreeNode p, TreeNode q) {
        if (root == null || root == p || root == q) return root;   // found a target (or dead end)
        TreeNode left = lca(root.left, p, q);
        TreeNode right = lca(root.right, p, q);
        if (left != null && right != null) return root;            // p and q split here
        return left != null ? left : right;                        // bubble up the side that found something
    }

    static void run(TreeNode root, int a, int b, int expected) {
        TreeNode r = lca(root, find(root, a), find(root, b));
        System.out.println("lca(" + a + "," + b + "): expected " + expected + " vs got " + r.val);
    }

    public static void main(String[] args) {
        /*
                    3
                 /     \
                5       1
               / \     / \
              6   2   0   8
                 / \
                7   4
        */
        TreeNode root = build(3, 5, 1, 6, 2, 0, 8, N, N, 7, 4);
        run(root, 5, 1, 3);
        run(root, 5, 4, 5);
        run(root, 7, 8, 3);
        run(root, 6, 4, 5);
    }
}
