// #170 Build tree from inorder & preorder
// Approach: preorder gives the next root; its index in inorder (hash map) splits
//           the range into left/right subtrees. Build left first so a shared
//           preorder pointer stays in sync.
// Time: O(n)   Space: O(n)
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

    static Map<Integer, Integer> pos = new HashMap<>();   // value -> index in inorder
    static int preIdx = 0;

    static TreeNode build(int[] pre, int lo, int hi) {
        if (lo > hi) return null;                 // empty inorder range
        int rootVal = pre[preIdx++];              // preorder picks the root
        TreeNode root = new TreeNode(rootVal);
        int m = pos.get(rootVal);                 // inorder splits around it
        root.left = build(pre, lo, m - 1);        // left first: preorder lists it first
        root.right = build(pre, m + 1, hi);
        return root;
    }

    static TreeNode buildTree(int[] preorder, int[] inorder) {
        pos.clear();
        preIdx = 0;
        for (int i = 0; i < inorder.length; i++) pos.put(inorder[i], i);
        return build(preorder, 0, inorder.length - 1);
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
                3
               / \
              9   20
                 /  \
                15   7
        */
        TreeNode root = buildTree(new int[]{3, 9, 20, 15, 7}, new int[]{9, 3, 15, 20, 7});
        System.out.println("expected [3,9,20,null,null,15,7] vs got " + levelString(root));
        System.out.println("expected [-1] vs got " + levelString(buildTree(new int[]{-1}, new int[]{-1})));
        System.out.println("expected [] vs got " + levelString(buildTree(new int[]{}, new int[]{})));
    }
}
