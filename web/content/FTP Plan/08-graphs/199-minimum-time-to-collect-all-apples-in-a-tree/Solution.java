// #199 Minimum time to collect all apples in a tree
// Approach: post-order DFS; the edge into child v is walked twice iff v's subtree has an apple.
// Time: O(n)   Space: O(n)
import java.util.*;

public class Solution {
    static int dfs(int u, int parent, List<List<Integer>> adj, boolean[] hasApple) {
        int total = 0;
        for (int v : adj.get(u)) {
            if (v == parent) continue;           // undirected tree: don't walk back up
            int t = dfs(v, u, adj, hasApple);
            if (t > 0 || hasApple[v]) total += t + 2;   // need to go down to v and come back
        }
        return total;
    }

    static int minTime(int n, int[][] edges, boolean[] hasApple) {
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < n; i++) adj.add(new ArrayList<>());
        for (int[] e : edges) { adj.get(e[0]).add(e[1]); adj.get(e[1]).add(e[0]); }
        return dfs(0, -1, adj, hasApple);
    }

    public static void main(String[] args) {
        int[][] edges = {{0, 1}, {0, 2}, {1, 4}, {1, 5}, {2, 3}, {2, 6}};
        System.out.println("expected 8 vs got " + minTime(7, edges, new boolean[]{false, false, true, false, true, true, false}));
        System.out.println("expected 6 vs got " + minTime(7, edges, new boolean[]{false, false, true, false, false, true, false}));
        System.out.println("expected 0 vs got " + minTime(7, edges, new boolean[7]));
    }
}
