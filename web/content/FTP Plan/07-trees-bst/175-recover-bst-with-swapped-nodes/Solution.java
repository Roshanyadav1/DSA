// #175 Recover BST with swapped nodes
// Approach: iterative inorder tracking prev. At each "drop" (prev.val > cur.val):
//           first drop -> first = prev; every drop -> second = cur. Swap their values.
//           Handles both adjacent (one drop) and non-adjacent (two drops) swaps.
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

    static void recoverTree(TreeNode root) {
        TreeNode first = null, second = null, prev = null;
        Deque<TreeNode> st = new ArrayDeque<>();
        TreeNode cur = root;
        while (cur != null || !st.isEmpty()) {
            while (cur != null) { st.push(cur); cur = cur.left; }
            cur = st.pop();
            if (prev != null && prev.val > cur.val) {   // a drop in the sorted order
                if (first == null) first = prev;        // left side of the FIRST drop
                second = cur;                           // right side of the LAST drop
            }
            prev = cur;
            cur = cur.right;
        }
        if (first != null && second != null) {
            int tmp = first.val;
            first.val = second.val;
            second.val = tmp;
        }
    }

    // Level order with "null" markers, trailing nulls trimmed (LeetCode format).
    static String levelString(TreeNode root) {
        List<String> out = new ArrayList<>();
        Queue<TreeNode> q = new LinkedList<>(); // LinkedList allows null elements
        q.add(root);
        while (!q.isEmpty()) {
            TreeNode cur = q.poll();
            if (cur == null) { out.add("null"); continue; }
            out.add(String.valueOf(cur.val));
            q.add(cur.left);
            q.add(cur.right);
        }
        while (!out.isEmpty() && out.get(out.size() - 1).equals("null")) out.remove(out.size() - 1);
        return "[" + String.join(",", out) + "]";
    }

    public static void main(String[] args) {
        /*
                3                2
               / \              / \
              1   4    ==>     1   4
                 /                /
                2                3
        */
        TreeNode a = build(3, 1, 4, N, N, 2);      // inorder 1 3 2 4: adjacent swap, one drop
        recoverTree(a);
        System.out.println("expected [2,1,4,null,null,3] vs got " + levelString(a));

        TreeNode b = build(1, 3, N, N, 2);         // inorder 3 2 1: non-adjacent swap, two drops
        recoverTree(b);
        System.out.println("expected [3,1,null,null,2] vs got " + levelString(b));
    }
}
