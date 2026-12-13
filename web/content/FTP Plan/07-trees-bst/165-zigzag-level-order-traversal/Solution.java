// #165 Zigzag level order traversal
// Approach: normal BFS; write the i-th popped node of a level at index i
//           (left->right) or sz-1-i (right->left), then flip the direction.
// Time: O(n)   Space: O(w)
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

    static String show(List<List<Integer>> v) {
        return v.stream().map(Solution::show1).collect(Collectors.joining(",", "[", "]"));
    }

    static String show1(List<Integer> v) {
        return v.stream().map(String::valueOf).collect(Collectors.joining(",", "[", "]"));
    }

    static List<List<Integer>> zigzagLevelOrder(TreeNode root) {
        List<List<Integer>> ans = new ArrayList<>();
        if (root == null) return ans;
        Queue<TreeNode> q = new ArrayDeque<>();
        q.add(root);
        boolean leftToRight = true;
        while (!q.isEmpty()) {
            int sz = q.size();
            Integer[] level = new Integer[sz];
            for (int i = 0; i < sz; i++) {
                TreeNode cur = q.poll();
                int idx = leftToRight ? i : sz - 1 - i;   // only the write position changes
                level[idx] = cur.val;
                if (cur.left != null) q.add(cur.left);    // children pushed in normal order
                if (cur.right != null) q.add(cur.right);
            }
            ans.add(Arrays.asList(level));
            leftToRight = !leftToRight;
        }
        return ans;
    }

    public static void main(String[] args) {
        /*
                3
               / \
              9   20
                 /  \
                15   7
        */
        System.out.println("expected [[3],[20,9],[15,7]] vs got "
                + show(zigzagLevelOrder(build(3, 9, 20, N, N, 15, 7))));
        System.out.println("expected [[1],[3,2],[4,5,6,7]] vs got "
                + show(zigzagLevelOrder(build(1, 2, 3, 4, 5, 6, 7))));
    }
}
