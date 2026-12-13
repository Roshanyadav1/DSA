// #164 Vertical order traversal (LeetCode 987 rules)
// Approach: BFS assigning (row, col) to every node; group by col in an ordered map,
//           then sort each column by (row, value).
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

    static String show(List<List<Integer>> v) {
        return v.stream().map(Solution::show1).collect(Collectors.joining(",", "[", "]"));
    }

    static String show1(List<Integer> v) {
        return v.stream().map(String::valueOf).collect(Collectors.joining(",", "[", "]"));
    }

    // Queue entry: node with its row and column.
    record Entry(TreeNode node, int row, int col) {}

    static List<List<Integer>> verticalTraversal(TreeNode root) {
        List<List<Integer>> ans = new ArrayList<>();
        if (root == null) return ans;
        TreeMap<Integer, List<int[]>> cols = new TreeMap<>();   // col -> list of {row, val}
        Queue<Entry> q = new ArrayDeque<>();
        q.add(new Entry(root, 0, 0));
        while (!q.isEmpty()) {
            Entry e = q.poll();
            cols.computeIfAbsent(e.col(), k -> new ArrayList<>()).add(new int[]{e.row(), e.node().val});
            if (e.node().left != null) q.add(new Entry(e.node().left, e.row() + 1, e.col() - 1));
            if (e.node().right != null) q.add(new Entry(e.node().right, e.row() + 1, e.col() + 1));
        }
        for (List<int[]> items : cols.values()) {               // TreeMap iterates cols left -> right
            // by row, then by value
            items.sort((x, y) -> x[0] != y[0] ? Integer.compare(x[0], y[0]) : Integer.compare(x[1], y[1]));
            List<Integer> column = new ArrayList<>();
            for (int[] it : items) column.add(it[1]);
            ans.add(column);
        }
        return ans;
    }

    public static void main(String[] args) {
        /*
                      1
                  2       3
                4   5   6   7     (5 and 6 share row 2, col 0)
        */
        System.out.println("expected [[4],[2],[1,5,6],[3],[7]] vs got "
                + show(verticalTraversal(build(1, 2, 3, 4, 5, 6, 7))));
        System.out.println("expected [[9],[3,15],[20],[7]] vs got "
                + show(verticalTraversal(build(3, 9, 20, N, N, 15, 7))));
    }
}
