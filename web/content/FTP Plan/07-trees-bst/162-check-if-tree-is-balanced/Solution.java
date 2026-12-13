// #162 Check if tree is balanced
// Approach: bottom-up height with -1 as an "unbalanced" sentinel that short-circuits
//           all the way to the root.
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

    // Returns the height of the subtree, or -1 if it is not balanced.
    static int check(TreeNode n) {
        if (n == null) return 0;
        int lh = check(n.left);
        if (lh == -1) return -1;              // left already unbalanced: stop early
        int rh = check(n.right);
        if (rh == -1) return -1;
        if (Math.abs(lh - rh) > 1) return -1; // imbalance at this node
        return 1 + Math.max(lh, rh);
    }

    static boolean isBalanced(TreeNode root) {
        return check(root) != -1;
    }

    public static void main(String[] args) {
        System.out.println("expected true vs got " + isBalanced(build(3, 9, 20, N, N, 15, 7)));
        System.out.println("expected false vs got " + isBalanced(build(1, 2, 2, 3, 3, N, N, 4, 4)));
        System.out.println("expected true vs got " + isBalanced(null) + " (empty)");
        System.out.println("expected false vs got " + isBalanced(build(1, N, 2, N, 3)) + " (3-node chain)");
    }
}
