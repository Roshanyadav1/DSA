// #155 Height of binary tree
// Approach: postorder recursion, height(node) = 1 + max(height(left), height(right)),
//           height(null) = 0 (counting nodes). Edge-count height = node-count - 1.
// Time: O(n)   Space: O(h) recursion stack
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

    static int height(TreeNode root) {
        if (root == null) return 0;                    // empty tree contributes 0 nodes
        int lh = height(root.left);
        int rh = height(root.right);
        return 1 + Math.max(lh, rh);                   // this node + taller subtree
    }

    public static void main(String[] args) {
        /*
                1
               / \
              2   3
             / \
            4   5
        */
        TreeNode root = build(1, 2, 3, 4, 5);
        System.out.println("expected 3 vs got " + height(root) + " (nodes)");
        System.out.println("expected 2 vs got " + (height(root) - 1) + " (edges)");
        System.out.println("expected 0 vs got " + height(null) + " (empty tree)");
    }
}
