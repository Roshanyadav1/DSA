// #180 Topological sorting
// Approach: Kahn's algorithm (repeatedly take in-degree-0 nodes); DFS post-order version included.
// Time: O(V + E)   Space: O(V)
import java.util.*;
import java.util.stream.*;

public class Solution {
    static List<Integer> topoSortKahn(int V, List<List<Integer>> adj) {
        int[] indeg = new int[V];
        List<Integer> order = new ArrayList<>();
        for (int u = 0; u < V; u++) for (int v : adj.get(u)) indeg[v]++;
        Deque<Integer> q = new ArrayDeque<>();
        for (int u = 0; u < V; u++) if (indeg[u] == 0) q.add(u);
        while (!q.isEmpty()) {
            int u = q.poll();
            order.add(u);
            for (int v : adj.get(u))
                if (--indeg[v] == 0) q.add(v);   // all prerequisites of v are done
        }
        return order;                            // size < V means there was a cycle
    }

    static void dfs(int u, List<List<Integer>> adj, boolean[] vis, List<Integer> post) {
        vis[u] = true;
        for (int v : adj.get(u)) if (!vis[v]) dfs(v, adj, vis, post);
        post.add(u);                             // u finishes after all its descendants
    }

    static List<Integer> topoSortDFS(int V, List<List<Integer>> adj) {
        boolean[] vis = new boolean[V];
        List<Integer> post = new ArrayList<>();
        for (int u = 0; u < V; u++) if (!vis[u]) dfs(u, adj, vis, post);
        Collections.reverse(post);
        return post;
    }

    static boolean isValid(int V, List<List<Integer>> adj, List<Integer> order) {
        if (order.size() != V) return false;
        int[] pos = new int[V];
        for (int i = 0; i < V; i++) pos[order.get(i)] = i;
        for (int u = 0; u < V; u++) for (int v : adj.get(u)) if (pos[u] > pos[v]) return false;
        return true;
    }

    static String str(List<Integer> v) {
        return v.stream().map(String::valueOf).collect(Collectors.joining(",", "[", "]"));
    }

    public static void main(String[] args) {
        int V = 6;
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < V; i++) adj.add(new ArrayList<>());
        int[][] edges = {{5, 2}, {5, 0}, {4, 0}, {4, 1}, {2, 3}, {3, 1}};
        for (int[] e : edges) adj.get(e[0]).add(e[1]);

        List<Integer> k = topoSortKahn(V, adj);
        List<Integer> d = topoSortDFS(V, adj);
        System.out.println("kahn expected [4,5,2,0,3,1] vs got " + str(k));
        System.out.println("dfs order " + str(d) + " valid: expected true vs got " + isValid(V, adj, d));
    }
}
