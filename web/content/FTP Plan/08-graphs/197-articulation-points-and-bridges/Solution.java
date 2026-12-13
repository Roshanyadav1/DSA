// #197 Articulation points & Bridges
// Approach: Tarjan's single DFS with discovery time tin[] and low-link low[].
//           Tree edge u->v is a bridge if low[v] > tin[u]; u is an articulation point if
//           low[v] >= tin[u] (non-root) or u is the root with 2+ DFS children.
// Time: O(V + E)   Space: O(V)
import java.util.*;

public class Solution {
    static class Tarjan {
        List<List<int[]>> adj = new ArrayList<>();   // {neighbour, edge id}
        int[] tin, low;
        boolean[] isAP;
        List<int[]> bridges = new ArrayList<>();
        int timer = 0;

        Tarjan(int V, int[][] edges) {
            tin = new int[V];
            Arrays.fill(tin, -1);
            low = new int[V];
            isAP = new boolean[V];
            for (int i = 0; i < V; i++) adj.add(new ArrayList<>());
            for (int i = 0; i < edges.length; i++) {
                adj.get(edges[i][0]).add(new int[]{edges[i][1], i});
                adj.get(edges[i][1]).add(new int[]{edges[i][0], i});
            }
            for (int u = 0; u < V; u++) if (tin[u] == -1) dfs(u, -1);
        }

        void dfs(int u, int parentEdge) {
            tin[u] = low[u] = timer++;
            int children = 0;
            for (int[] e : adj.get(u)) {
                int v = e[0], id = e[1];
                if (id == parentEdge) continue;            // skip only the edge we came in on
                if (tin[v] != -1) {
                    low[u] = Math.min(low[u], tin[v]);     // back edge
                } else {
                    dfs(v, id);
                    children++;
                    low[u] = Math.min(low[u], low[v]);
                    if (low[v] > tin[u]) bridges.add(new int[]{Math.min(u, v), Math.max(u, v)});
                    if (parentEdge != -1 && low[v] >= tin[u]) isAP[u] = true;
                }
            }
            if (parentEdge == -1 && children > 1) isAP[u] = true;   // root rule
        }
    }

    public static void main(String[] args) {
        int[][] edges = {{0, 1}, {1, 2}, {2, 0}, {1, 3}, {3, 4}};
        Tarjan t = new Tarjan(5, edges);
        StringBuilder sb = new StringBuilder("articulation points expected [1,3] vs got [");
        boolean first = true;
        for (int u = 0; u < 5; u++) if (t.isAP[u]) { sb.append(first ? "" : ",").append(u); first = false; }
        System.out.println(sb.append("]"));
        t.bridges.sort((a, b) -> a[0] != b[0] ? Integer.compare(a[0], b[0]) : Integer.compare(a[1], b[1]));
        sb = new StringBuilder("bridges expected [1-3,3-4] vs got [");
        for (int i = 0; i < t.bridges.size(); i++)
            sb.append(i > 0 ? "," : "").append(t.bridges.get(i)[0]).append("-").append(t.bridges.get(i)[1]);
        System.out.println(sb.append("]"));
    }
}
