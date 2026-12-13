// #196 Strongly connected components (Kosaraju's)
// Approach: (1) DFS, push vertices by finish time; (2) transpose the graph; (3) DFS the transpose
//           in decreasing finish time; each DFS tree is one SCC.
// Time: O(V + E)   Space: O(V + E)
import java.util.*;

public class Solution {
    static void dfs1(int u, List<List<Integer>> adj, boolean[] vis, Deque<Integer> st) {
        vis[u] = true;
        for (int v : adj.get(u)) if (!vis[v]) dfs1(v, adj, vis, st);
        st.push(u);                                 // pushed after all descendants finish
    }

    static void dfs2(int u, List<List<Integer>> radj, boolean[] vis, List<Integer> comp) {
        vis[u] = true;
        comp.add(u);
        for (int v : radj.get(u)) if (!vis[v]) dfs2(v, radj, vis, comp);
    }

    static List<List<Integer>> kosaraju(int V, List<List<Integer>> adj) {
        boolean[] vis = new boolean[V];
        Deque<Integer> st = new ArrayDeque<>();
        for (int u = 0; u < V; u++) if (!vis[u]) dfs1(u, adj, vis, st);

        List<List<Integer>> radj = new ArrayList<>();   // transpose: reverse every edge
        for (int i = 0; i < V; i++) radj.add(new ArrayList<>());
        for (int u = 0; u < V; u++) for (int v : adj.get(u)) radj.get(v).add(u);

        Arrays.fill(vis, false);
        List<List<Integer>> sccs = new ArrayList<>();
        while (!st.isEmpty()) {
            int u = st.pop();
            if (vis[u]) continue;
            List<Integer> comp = new ArrayList<>();
            dfs2(u, radj, vis, comp);               // can only reach u's own SCC in the transpose
            Collections.sort(comp);
            sccs.add(comp);
        }
        return sccs;
    }

    public static void main(String[] args) {
        int V = 5;
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < V; i++) adj.add(new ArrayList<>());
        int[][] edges = {{1, 0}, {0, 2}, {2, 1}, {0, 3}, {3, 4}};
        for (int[] e : edges) adj.get(e[0]).add(e[1]);
        List<List<Integer>> sccs = kosaraju(V, adj);
        System.out.println("expected 3 vs got " + sccs.size());
        StringBuilder sb = new StringBuilder("expected {0,1,2} {3} {4} vs got");
        for (List<Integer> c : sccs) {
            sb.append(" {");
            for (int i = 0; i < c.size(); i++) sb.append(i > 0 ? "," : "").append(c.get(i));
            sb.append("}");
        }
        System.out.println(sb);
    }
}
