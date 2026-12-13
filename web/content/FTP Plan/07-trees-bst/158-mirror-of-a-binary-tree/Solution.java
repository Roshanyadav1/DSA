// #158 Mirror of a binary tree
// Approach: at every node swap left and right, then mirror both subtrees (preorder).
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

    // Level order values (no null markers) for printing.
    static String levelString(TreeNode root) {
        StringBuilder s = new StringBuilder("[");
        Queue<TreeNode> q = new ArrayDeque<>();
        if (root != null) q.add(root);
        boolean first = true;
        while (!q.isEmpty()) {
            TreeNode cur = q.poll();
            s.append(first ? "" : ",").append(cur.val);
            first = false;
            if (cur.left != null) q.add(cur.left);
            if (cur.right != null) q.add(cur.right);
        }
        return s.append("]").toString();
    }

    static TreeNode mirror(TreeNode root) {
        if (root == null) return null;
        TreeNode tmp = root.left;   // flip this level
        root.left = root.right;
        root.right = tmp;
        mirror(root.left);          // then flip inside each subtree
        mirror(root.right);
        return root;
    }

    public static void main(String[] args) {
        /*
              4                    4
            /   \                /   \
           2     7     ==>      7     2
          / \   / \            / \   / \
         1   3 6   9          9   6 3   1
        */
        TreeNode root = build(4, 2, 7, 1, 3, 6, 9);
        System.out.println("expected [4,7,2,9,6,3,1] vs got " + levelString(mirror(root)));
        System.out.println("expected [] vs got " + levelString(mirror(null)));
    }
}
