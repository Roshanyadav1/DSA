// #160 Maximum depth of binary tree
// Approach: BFS level counting (stack-safe) + the one-line recursive DFS for comparison.
// Time: O(n)   Space: O(w) for BFS, O(h) for DFS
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

    static int maxDepthBFS(TreeNode root) {
        if (root == null) return 0;
        Queue<TreeNode> q = new ArrayDeque<>();
        q.add(root);
        int depth = 0;
        while (!q.isEmpty()) {
            depth++;                              // one round = one level
            int sz = q.size();
            while (sz-- > 0) {
                TreeNode cur = q.poll();
                if (cur.left != null) q.add(cur.left);
                if (cur.right != null) q.add(cur.right);
            }
        }
        return depth;
    }

    static int maxDepthDFS(TreeNode root) {
        return root != null ? 1 + Math.max(maxDepthDFS(root.left), maxDepthDFS(root.right)) : 0;
    }

    public static void main(String[] args) {
        /*
                3
               / \
              9   20
                 /  \
                15   7
        */
        TreeNode root = build(3, 9, 20, N, N, 15, 7);
        System.out.println("expected 3 vs got " + maxDepthBFS(root) + " (BFS)");
        System.out.println("expected 3 vs got " + maxDepthDFS(root) + " (DFS)");

        // Deep chain of 100000 nodes: BFS handles it without recursion.
        TreeNode chain = new TreeNode(0);
        TreeNode p = chain;
        for (int i = 1; i < 100000; i++) { p.right = new TreeNode(i); p = p.right; }
        System.out.println("expected 100000 vs got " + maxDepthBFS(chain) + " (skewed, BFS)");
    }
}
