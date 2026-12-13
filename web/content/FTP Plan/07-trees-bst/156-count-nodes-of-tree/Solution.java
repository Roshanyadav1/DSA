// #156 Count nodes of tree
// Approach: (1) any tree: 1 + count(left) + count(right)  -> O(n)
//           (2) complete tree: if leftmost depth == rightmost depth the subtree is
//               perfect and has 2^h - 1 nodes, else recurse  -> O(log^2 n)
// Time: O(n) / O(log^2 n)   Space: O(h)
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

    static int countSimple(TreeNode root) {
        if (root == null) return 0;
        return 1 + countSimple(root.left) + countSimple(root.right);
    }

    static int countComplete(TreeNode root) {
        if (root == null) return 0;
        int lh = 0, rh = 0;
        for (TreeNode p = root; p != null; p = p.left) lh++;   // depth along the left spine
        for (TreeNode p = root; p != null; p = p.right) rh++;  // depth along the right spine
        if (lh == rh) return (1 << lh) - 1;                    // perfect subtree: closed formula
        return 1 + countComplete(root.left) + countComplete(root.right);
    }

    public static void main(String[] args) {
        /*
                1
              /   \
             2     3
            / \   /
           4   5 6
        */
        TreeNode root = build(1, 2, 3, 4, 5, 6);
        System.out.println("expected 6 vs got " + countSimple(root) + " (simple DFS)");
        System.out.println("expected 6 vs got " + countComplete(root) + " (complete-tree trick)");
        TreeNode perfect = build(1, 2, 3, 4, 5, 6, 7);
        System.out.println("expected 7 vs got " + countComplete(perfect) + " (perfect tree)");
        System.out.println("expected 0 vs got " + countComplete(null) + " (empty)");
    }
}
