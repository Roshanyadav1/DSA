// #163 Boundary traversal
// Approach: root + left wall (top-down, no leaves) + all leaves (DFS, left->right)
//           + right wall (bottom-up, no leaves). Excluding leaves from the walls
//           guarantees no node is printed twice.
// Time: O(n)   Space: O(h) recursion (+ O(n) output)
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

    static String show(List<Integer> v) {
        return v.stream().map(String::valueOf).collect(Collectors.joining(",", "[", "]"));
    }

    static boolean isLeaf(TreeNode n) {
        return n.left == null && n.right == null;
    }

    static void addLeaves(TreeNode n, List<Integer> out) {
        if (n == null) return;
        if (isLeaf(n)) { out.add(n.val); return; }
        addLeaves(n.left, out);     // left before right -> leaves come out left to right
        addLeaves(n.right, out);
    }

    static List<Integer> boundary(TreeNode root) {
        List<Integer> res = new ArrayList<>();
        if (root == null) return res;
        if (!isLeaf(root)) res.add(root.val);   // a lone root is added by addLeaves

        // left wall, top-down, skipping leaves
        for (TreeNode cur = root.left; cur != null; cur = cur.left != null ? cur.left : cur.right)
            if (!isLeaf(cur)) res.add(cur.val);

        addLeaves(root, res);

        // right wall, collected top-down then appended bottom-up
        List<Integer> wall = new ArrayList<>();
        for (TreeNode cur = root.right; cur != null; cur = cur.right != null ? cur.right : cur.left)
            if (!isLeaf(cur)) wall.add(cur.val);
        Collections.reverse(wall);
        res.addAll(wall);
        return res;
    }

    public static void main(String[] args) {
        /*
                1
              /   \
             2     3
            / \   / \
           4   5 6   7
              / \
             8   9
        */
        TreeNode root = build(1, 2, 3, 4, 5, 6, 7, N, N, 8, 9);
        System.out.println("expected [1,2,4,8,9,6,7,3] vs got " + show(boundary(root)));
        System.out.println("expected [1] vs got " + show(boundary(build(1))) + " (single node)");
        /*
            1
             \
              2
             / \
            3   4
        */
        System.out.println("expected [1,3,4,2] vs got " + show(boundary(build(1, N, 2, 3, 4))) + " (no left subtree)");
    }
}
