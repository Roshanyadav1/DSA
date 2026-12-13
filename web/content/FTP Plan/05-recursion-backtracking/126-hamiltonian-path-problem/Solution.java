// #126 Hamiltonian path problem
// Approach: backtracking from every start vertex; extend the path to unvisited neighbours,
//           succeed when the path holds all N vertices. Bitmask DP shown as a cross-check.
// Time: O(N!) worst case (DP: O(2^N * N^2))   Space: O(N^2) adjacency + O(N) recursion
import java.util.ArrayList;
import java.util.List;

public class Solution {
    static class Hamiltonian {
        int n;
        boolean[][] adj;
        boolean[] vis;

        boolean dfs(int u, int count, List<Integer> path) {
            if (count == n) return true;                // every vertex is on the path
            for (int v = 1; v <= n; v++) {
                if (!adj[u][v] || vis[v]) continue;
                vis[v] = true;
                path.add(v);
                if (dfs(v, count + 1, path)) return true;
                path.remove(path.size() - 1);           // backtrack
                vis[v] = false;
            }
            return false;
        }

        boolean findPath(int N, int[][] edges, List<Integer> path) {
            n = N;
            adj = new boolean[n + 1][n + 1];
            for (int[] e : edges)
                if (e[0] != e[1]) adj[e[0]][e[1]] = adj[e[1]][e[0]] = true;   // ignore self-loops
            for (int s = 1; s <= n; s++) {                                    // the path may start anywhere
                vis = new boolean[n + 1];
                vis[s] = true;
                path.clear();
                path.add(s);
                if (dfs(s, 1, path)) return true;
            }
            path.clear();
            return false;
        }
    }

    // dp[mask][v]: some simple path visits exactly the vertices in mask (0-indexed) and ends at v
    static boolean hamiltonianDP(int n, int[][] edges) {
        boolean[][] adj = new boolean[n][n];
        for (int[] e : edges) adj[e[0] - 1][e[1] - 1] = adj[e[1] - 1][e[0] - 1] = true;
        boolean[][] dp = new boolean[1 << n][n];
        for (int v = 0; v < n; v++) dp[1 << v][v] = true;
        for (int mask = 1; mask < (1 << n); mask++)
            for (int v = 0; v < n; v++) {
                if (!dp[mask][v]) continue;
                for (int w = 0; w < n; w++)
                    if (adj[v][w] && (mask >> w & 1) == 0) dp[mask | 1 << w][w] = true;
            }
        for (int v = 0; v < n; v++)
            if (dp[(1 << n) - 1][v]) return true;
        return false;
    }

    public static void main(String[] args) {
        Hamiltonian h = new Hamiltonian();
        int[] ns = {4, 4, 5};
        int[][][] edgeSets = {
            {{1, 2}, {2, 3}, {3, 4}, {2, 4}},
            {{1, 2}, {2, 3}, {2, 4}},
            {{1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 1}, {1, 3}},
        };
        boolean[] expected = {true, false, true};
        for (int t = 0; t < ns.length; t++) {
            List<Integer> path = new ArrayList<>();
            boolean got = h.findPath(ns[t], edgeSets[t], path);
            StringBuilder sb = new StringBuilder("N = " + ns[t] + ": expected " + expected[t] + " vs got " + got
                    + " (DP " + hamiltonianDP(ns[t], edgeSets[t]) + ")");
            if (got) {
                sb.append("  path");
                for (int v : path) sb.append(' ').append(v);
            }
            System.out.println(sb);
        }
    }
}
