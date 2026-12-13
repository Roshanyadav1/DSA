// #168 Maximum path sum in binary tree
// Approach: postorder gain(); drop negative child gains (max(0, ...)), record the
//           path bending at each node (val + L + R) in a global max, and return the
//           best single arm (val + max(L, R)) to the parent.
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

    static int best = Integer.MIN_VALUE;   // MIN_VALUE, not 0: all-negative trees must work

    static int gain(TreeNode n) {
        if (n == null) return 0;
        int l = Math.max(0, gain(n.left));    // a negative branch is better skipped
        int r = Math.max(0, gain(n.right));
        best = Math.max(best, n.val + l + r); // path that bends at n
        return n.val + Math.max(l, r);        // parent may extend only one arm
    }

    static int maxPathSum(TreeNode root) {
        best = Integer.MIN_VALUE;
        gain(root);
        return best;
    }

    public static void main(String[] args) {
        /*
               -10
               /  \
              9    20
                  /  \
                 15   7
        */
        System.out.println("expected 42 vs got " + maxPathSum(build(-10, 9, 20, N, N, 15, 7)));
        System.out.println("expected 6 vs got " + maxPathSum(build(1, 2, 3)));
        System.out.println("expected -1 vs got " + maxPathSum(build(-2, -1)) + " (all negative)");
    }
}
