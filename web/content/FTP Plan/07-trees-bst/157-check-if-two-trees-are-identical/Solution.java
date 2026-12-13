// #157 Check if two trees are identical
// Approach: walk both trees in lockstep; roots equal && left subtrees identical
//           && right subtrees identical. Null checks decide the shape.
// Time: O(min(n, m))   Space: O(h)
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

    static boolean isSameTree(TreeNode p, TreeNode q) {
        if (p == null && q == null) return true;           // both ended at the same spot
        if (p == null || q == null) return false;          // shape differs
        if (p.val != q.val) return false;                  // value differs
        return isSameTree(p.left, q.left) && isSameTree(p.right, q.right);
    }

    public static void main(String[] args) {
        TreeNode a = build(1, 2, 3);
        TreeNode b = build(1, 2, 3);
        System.out.println("expected true vs got " + isSameTree(a, b));

        TreeNode c = build(1, 2);        // 2 is the left child
        TreeNode d = build(1, N, 2);     // 2 is the right child
        System.out.println("expected false vs got " + isSameTree(c, d));

        System.out.println("expected true vs got " + isSameTree(null, null) + " (both empty)");
    }
}
