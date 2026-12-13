// #171 Morris inorder traversal
// Approach: thread the inorder predecessor's null right pointer back to the
//           current node (first visit), follow it back up, then remove it and
//           visit the node (second visit). No stack, no recursion.
// Time: O(n) (each edge walked at most twice)   Space: O(1) extra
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

    static List<Integer> morrisInorder(TreeNode root) {
        List<Integer> res = new ArrayList<>();
        TreeNode cur = root;
        while (cur != null) {
            if (cur.left == null) {              // nothing on the left: visit and go right
                res.add(cur.val);
                cur = cur.right;                 // may follow a thread back up
            } else {
                TreeNode pre = cur.left;         // inorder predecessor = rightmost of left subtree
                while (pre.right != null && pre.right != cur) pre = pre.right;
                if (pre.right == null) {         // first arrival: build the thread
                    pre.right = cur;
                    cur = cur.left;
                } else {                         // second arrival: left side done
                    pre.right = null;            // remove the thread (restore the tree)
                    res.add(cur.val);
                    cur = cur.right;
                }
            }
        }
        return res;
    }

    static void inorderRec(TreeNode n, List<Integer> out) {
        if (n == null) return;
        inorderRec(n.left, out);
        out.add(n.val);
        inorderRec(n.right, out);
    }

    public static void main(String[] args) {
        /*
                 1
               /   \
              2     3
             / \     \
            4   5     6
        */
        TreeNode root = build(1, 2, 3, 4, 5, N, 6);
        System.out.println("expected [4,2,5,1,3,6] vs got " + show(morrisInorder(root)));
        List<Integer> check = new ArrayList<>();
        inorderRec(root, check);                 // would loop / differ if threads were left behind
        System.out.println("tree restored: expected [4,2,5,1,3,6] vs got " + show(check));
        System.out.println("expected [] vs got " + show(morrisInorder(null)));
    }
}
