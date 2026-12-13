// #172 Kth smallest element in BST
// Approach: iterative inorder (sorted order for a BST); the k-th pop is the answer.
// Time: O(h + k)   Space: O(h)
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

    static int kthSmallest(TreeNode root, int k) {
        Deque<TreeNode> st = new ArrayDeque<>();
        TreeNode cur = root;
        while (cur != null || !st.isEmpty()) {
            while (cur != null) {                 // push the left spine
                st.push(cur);
                cur = cur.left;
            }
            TreeNode node = st.pop();             // next smallest value
            if (--k == 0) return node.val;        // k-th pop -> done, skip the rest
            cur = node.right;
        }
        return -1;                                // only if k > n
    }

    public static void main(String[] args) {
        /*
                5
               / \
              3   6
             / \
            2   4
           /
          1
        */
        TreeNode root = build(5, 3, 6, 2, 4, N, N, 1);
        System.out.println("expected 3 vs got " + kthSmallest(root, 3));
        System.out.println("expected 1 vs got " + kthSmallest(root, 1) + " (minimum)");
        System.out.println("expected 6 vs got " + kthSmallest(root, 6) + " (maximum)");
        System.out.println("expected 1 vs got " + kthSmallest(build(3, 1, 4, N, 2), 1));
    }
}
