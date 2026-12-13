// #167 Bottom view of binary tree
// Approach: BFS with horizontal distance (hd); overwrite map[hd] on every visit so
//           the LAST (bottommost, later-in-level-order) node per column remains.
// Time: O(n log n)   Space: O(n)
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

    // Queue entry: node with its horizontal distance from the root.
    record Entry(TreeNode node, int hd) {}

    static List<Integer> bottomView(TreeNode root) {
        List<Integer> res = new ArrayList<>();
        if (root == null) return res;
        TreeMap<Integer, Integer> bottom = new TreeMap<>();   // hd -> last seen value
        Queue<Entry> q = new ArrayDeque<>();
        q.add(new Entry(root, 0));
        while (!q.isEmpty()) {
            Entry e = q.poll();
            bottom.put(e.hd(), e.node().val);                 // later (deeper) nodes overwrite earlier ones
            if (e.node().left != null) q.add(new Entry(e.node().left, e.hd() - 1));
            if (e.node().right != null) q.add(new Entry(e.node().right, e.hd() + 1));
        }
        res.addAll(bottom.values());
        return res;
    }

    public static void main(String[] args) {
        /*
                      20
                    /    \
                   8      22
                  / \       \
                 5   3       25
                    / \
                  10   14
        */
        TreeNode root = build(20, 8, 22, 5, 3, N, 25, N, N, 10, 14);
        System.out.println("expected [5,10,3,14,25] vs got " + show(bottomView(root)));
        // 5 and 6 tie at hd 0, depth 2 -> later one (6) wins
        System.out.println("expected [4,2,6,3,7] vs got " + show(bottomView(build(1, 2, 3, 4, 5, 6, 7))));
    }
}
