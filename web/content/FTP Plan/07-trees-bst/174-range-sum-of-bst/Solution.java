// #174 Range sum of BST
// Approach: DFS that prunes using BST order: val < low -> only right subtree can
//           help; val > high -> only left; otherwise count it and go both ways.
// Time: O(h + m) typical, O(n) worst   Space: O(h)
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

    static long rangeSumBST(TreeNode root, int low, int high) {
        if (root == null) return 0;
        if (root.val < low) return rangeSumBST(root.right, low, high);   // left side is even smaller
        if (root.val > high) return rangeSumBST(root.left, low, high);   // right side is even larger
        return (long) root.val + rangeSumBST(root.left, low, high) + rangeSumBST(root.right, low, high);
    }

    public static void main(String[] args) {
        /*
                10
               /  \
              5    15
             / \     \
            3   7     18
        */
        TreeNode root = build(10, 5, 15, 3, 7, N, 18);
        System.out.println("expected 32 vs got " + rangeSumBST(root, 7, 15));
        TreeNode root2 = build(10, 5, 15, 3, 7, 13, 18, 1, N, 6);
        System.out.println("expected 23 vs got " + rangeSumBST(root2, 6, 10));
        System.out.println("expected 0 vs got " + rangeSumBST(root, 100, 200) + " (range outside)");
    }
}
