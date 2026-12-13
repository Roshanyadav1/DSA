// #159 Diameter of binary tree
// Approach: postorder height(); at each node the longest path bending there has
//           lh + rh edges -> keep a global max, return 1 + max(lh, rh) upward.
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

    static int best = 0;

    static int height(TreeNode n) {
        if (n == null) return 0;
        int lh = height(n.left);
        int rh = height(n.right);
        best = Math.max(best, lh + rh);   // path that bends at n: lh + rh edges
        return 1 + Math.max(lh, rh);      // parent can extend only one arm
    }

    static int diameterOfBinaryTree(TreeNode root) {
        best = 0;
        height(root);
        return best;
    }

    public static void main(String[] args) {
        /*
                1
               / \
              2   3
             / \
            4   5
        */
        System.out.println("expected 3 vs got " + diameterOfBinaryTree(build(1, 2, 3, 4, 5)));
        /*
            longest path avoids the root: 5-3-2-4-6 (4 edges)
                1
               /
              2
             / \
            3   4
           /     \
          5       6
        */
        System.out.println("expected 4 vs got " + diameterOfBinaryTree(build(1, 2, N, 3, 4, 5, N, N, 6)));
    }
}
