// #129 M Coloring Problem (Graph + Backtracking)
// Approach: color vertices 0..V-1 in order; try each color not used by an adjacent vertex; backtrack on dead ends.
// Time: O(m^V) worst case   Space: O(V + E) graph + O(V) colors/recursion
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Solution {
    static class MColoring {
        List<List<Integer>> adj;
        int[] color;            // 0 = uncolored, otherwise 1..m
        int m;

        boolean safe(int v, int c) {
            for (int u : adj.get(v))
                if (color[u] == c) return false;   // a neighbour already has color c
            return true;
        }

        boolean solve(int v) {
            if (v == adj.size()) return true;      // every vertex colored
            for (int c = 1; c <= m; c++) {
                if (!safe(v, c)) continue;
                color[v] = c;
                if (solve(v + 1)) return true;
                color[v] = 0;                      // backtrack
            }
            return false;
        }

        boolean graphColoring(int V, int[][] edges, int colors, int[][] out) {
            adj = new ArrayList<>();
            for (int i = 0; i < V; i++) adj.add(new ArrayList<>());
            for (int[] e : edges) {
                adj.get(e[0]).add(e[1]);
                adj.get(e[1]).add(e[0]);
            }
            m = colors;
            color = new int[V];
            boolean ok = solve(0);
            out[0] = color.clone();
            return ok;
        }
    }

    public static void main(String[] args) {
        MColoring mc = new MColoring();
        int[][] edges = {{0, 1}, {1, 2}, {2, 3}, {3, 0}, {0, 2}};
        int[] ms = {3, 2};
        boolean[] expected = {true, false};
        for (int t = 0; t < ms.length; t++) {
            int[][] col = new int[1][];
            boolean got = mc.graphColoring(4, edges, ms[t], col);
            StringBuilder sb = new StringBuilder("m = " + ms[t] + ": expected " + expected[t] + " vs got " + got);
            if (got) sb.append("  colors ").append(Arrays.toString(col[0])).append(" (expected [1, 2, 3, 2])");
            System.out.println(sb);
        }
    }
}
