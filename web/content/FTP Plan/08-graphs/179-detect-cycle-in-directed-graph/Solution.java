// #179 Detect cycle in directed graph
// Approach: 3-colour DFS (0 = unvisited, 1 = on current path, 2 = done). An edge to a colour-1
//           node is a back edge, i.e. a cycle. Kahn's BFS version included.
// Time: O(V + E)   Space: O(V)
import java.util.*;

public class Solution {
    static boolean dfs(int u, List<List<Integer>> adj, int[] color) {
        color[u] = 1;                         // u is on the current path
        for (int v : adj.get(u)) {
            if (color[v] == 1) return true;   // back edge to an ancestor
            if (color[v] == 0 && dfs(v, adj, color)) return true;
        }
        color[u] = 2;                         // leaving the path
        return false;
    }

    static boolean isCyclic(int V, List<List<Integer>> adj) {
        int[] color = new int[V];
        for (int u = 0; u < V; u++)
            if (color[u] == 0 && dfs(u, adj, color)) return true;
        return false;
    }

    static boolean isCyclicKahn(int V, List<List<Integer>> adj) {
        int[] indeg = new int[V];
        for (int u = 0; u < V; u++) for (int v : adj.get(u)) indeg[v]++;
        Deque<Integer> q = new ArrayDeque<>();
        for (int u = 0; u < V; u++) if (indeg[u] == 0) q.add(u);
        int removed = 0;
        while (!q.isEmpty()) {
            int u = q.poll();
            removed++;
            for (int v : adj.get(u)) if (--indeg[v] == 0) q.add(v);
        }
        return removed < V;                   // nodes never freed are stuck on a cycle
    }

    static List<List<Integer>> graph(int[][] rows) {
        List<List<Integer>> adj = new ArrayList<>();
        for (int[] r : rows) {
            List<Integer> l = new ArrayList<>();
            for (int x : r) l.add(x);
            adj.add(l);
        }
        return adj;
    }

    public static void main(String[] args) {
        List<List<Integer>> a1 = graph(new int[][]{{1}, {2}, {3}, {1}});
        List<List<Integer>> a2 = graph(new int[][]{{1, 2}, {3}, {3}, {}});
        System.out.println("expected true vs got " + isCyclic(4, a1) + " (kahn " + isCyclicKahn(4, a1) + ")");
        System.out.println("expected false vs got " + isCyclic(4, a2) + " (kahn " + isCyclicKahn(4, a2) + ")");
    }
}
