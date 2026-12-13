// #173 Convert BST to doubly linked list
// Approach: inorder DFS with a 'prev' pointer; link prev <-> cur at each visit.
//           left = prev, right = next. The first visited node is the head.
// Time: O(n)   Space: O(h) recursion (in-place, no new nodes)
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

    static TreeNode prev = null;   // last node already in the list
    static TreeNode head = null;

    static void inorder(TreeNode cur) {
        if (cur == null) return;
        inorder(cur.left);
        if (prev == null) head = cur;       // first (smallest) node
        else {
            prev.right = cur;               // prev's right subtree is already finished
            cur.left = prev;                // cur's left subtree is already finished
        }
        prev = cur;
        inorder(cur.right);                 // cur.right is rewired only after this call starts
    }

    static TreeNode bstToDll(TreeNode root) {
        prev = null;
        head = null;
        inorder(root);
        return head;
    }

    public static void main(String[] args) {
        /*
                10
               /  \
              5    20
             / \     \
            3   7     30
        */
        TreeNode h = bstToDll(build(10, 5, 20, 3, 7, N, 30));
        StringBuilder fwd = new StringBuilder(), bwd = new StringBuilder();
        TreeNode tail = null;
        for (TreeNode p = h; p != null; p = p.right) { fwd.append(p.val).append(' '); tail = p; }
        for (TreeNode p = tail; p != null; p = p.left) bwd.append(p.val).append(' ');   // checks prev links
        System.out.println("forward:  expected 3 5 7 10 20 30  vs got " + fwd);
        System.out.println("backward: expected 30 20 10 7 5 3  vs got " + bwd);
        System.out.println("empty: expected null vs got " + (bstToDll(null) != null ? "non-null" : "null"));
    }
}
