// #184 Connected components in graph
// Approach: count how many times a fresh DFS has to be started; Union-Find version included.
// Time: O(V + E)   Space: O(V + E)
import java.util.*;

public class Solution {
    static void dfs(int u, List<List<Integer>> adj, boolean[] vis) {
        vis[u] = true;
        for (int v : adj.get(u)) if (!vis[v]) dfs(v, adj, vis);
    }

    static int countComponents(int n, int[][] edges) {
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < n; i++) adj.add(new ArrayList<>());
        for (int[] e : edges) { adj.get(e[0]).add(e[1]); adj.get(e[1]).add(e[0]); }
        boolean[] vis = new boolean[n];
        int count = 0;
        for (int s = 0; s < n; s++)
            if (!vis[s]) { count++; dfs(s, adj, vis); }   // new component found
        return count;
    }

    static class DSU {
        int[] p, sz;
        int comps;

        DSU(int n) {
            p = new int[n];
            sz = new int[n];
            comps = n;
            for (int i = 0; i < n; i++) { p[i] = i; sz[i] = 1; }
        }

        int find(int x) {
            if (p[x] != x) p[x] = find(p[x]);   // path compression
            return p[x];
        }

        void unite(int a, int b) {
            a = find(a); b = find(b);
            if (a == b) return;
            if (sz[a] < sz[b]) { int t = a; a = b; b = t; }   // union by size
            p[b] = a; sz[a] += sz[b];
            comps--;                           // two components became one
        }
    }

    static int countComponentsDSU(int n, int[][] edges) {
        DSU d = new DSU(n);
        for (int[] e : edges) d.unite(e[0], e[1]);
        return d.comps;
    }

    public static void main(String[] args) {
        int[][] e1 = {{0, 1}, {1, 2}, {3, 4}};
        System.out.println("expected 2 vs got " + countComponents(5, e1) + " (dsu " + countComponentsDSU(5, e1) + ")");
        int[][] none = {};
        System.out.println("expected 4 vs got " + countComponents(4, none) + " (dsu " + countComponentsDSU(4, none) + ")");
    }
}
