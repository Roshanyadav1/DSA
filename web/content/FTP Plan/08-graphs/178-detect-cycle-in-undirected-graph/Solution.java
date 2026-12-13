// #178 Detect cycle in undirected graph
// Approach: DFS remembering the parent; a visited neighbour that is not the parent closes a cycle.
//           Union-Find version included as an alternative.
// Time: O(V + E)   Space: O(V)
import java.util.*;

public class Solution {
    static boolean dfs(int u, int parent, List<List<Integer>> adj, boolean[] visited) {
        visited[u] = true;
        for (int v : adj.get(u)) {
            if (!visited[v]) {
                if (dfs(v, u, adj, visited)) return true;
            } else if (v != parent) {
                return true;              // reached an already visited node by a different edge
            }
        }
        return false;
    }

    static boolean isCycle(int V, List<List<Integer>> adj) {
        boolean[] visited = new boolean[V];
        for (int s = 0; s < V; s++)       // graph may be disconnected
            if (!visited[s] && dfs(s, -1, adj, visited)) return true;
        return false;
    }

    // Union-Find on the edge list
    static int findRoot(int[] p, int x) {
        if (p[x] != x) p[x] = findRoot(p, p[x]);   // path compression
        return p[x];
    }

    static boolean isCycleDSU(int V, int[][] edges) {
        int[] p = new int[V];
        for (int i = 0; i < V; i++) p[i] = i;
        for (int[] e : edges) {
            int a = findRoot(p, e[0]), b = findRoot(p, e[1]);
            if (a == b) return true;      // already connected: this edge closes a cycle
            p[a] = b;
        }
        return false;
    }

    static List<List<Integer>> build(int V, int[][] edges) {
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < V; i++) adj.add(new ArrayList<>());
        for (int[] e : edges) { adj.get(e[0]).add(e[1]); adj.get(e[1]).add(e[0]); }
        return adj;
    }

    public static void main(String[] args) {
        int[][] e1 = {{0, 1}, {1, 2}, {2, 3}, {3, 1}, {3, 4}};
        int[][] e2 = {{0, 1}, {1, 2}, {2, 3}};
        System.out.println("expected true vs got " + isCycle(5, build(5, e1)) + " (dsu " + isCycleDSU(5, e1) + ")");
        System.out.println("expected false vs got " + isCycle(4, build(4, e2)) + " (dsu " + isCycleDSU(4, e2) + ")");
    }
}
