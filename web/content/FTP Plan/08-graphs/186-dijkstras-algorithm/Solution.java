// #186 Dijkstra's algorithm
// Approach: min-heap of (distance, node); always finalize the closest node, relax its edges,
//           skip stale heap entries. Requires non-negative weights.
// Time: O((V + E) log V)   Space: O(V + E)
import java.util.*;
import java.util.stream.*;

public class Solution {
    // adj.get(u) holds {v, w} pairs
    static int[] dijkstra(int V, List<List<int[]>> adj, int src) {
        final int INF = Integer.MAX_VALUE;
        int[] dist = new int[V];
        Arrays.fill(dist, INF);
        PriorityQueue<int[]> pq = new PriorityQueue<>((a, b) -> Integer.compare(a[0], b[0]));   // {dist, node}
        dist[src] = 0;
        pq.add(new int[]{0, src});
        while (!pq.isEmpty()) {
            int[] top = pq.poll();
            int d = top[0], u = top[1];
            if (d > dist[u]) continue;              // stale entry: a shorter path was already found
            for (int[] edge : adj.get(u)) {
                int v = edge[0], w = edge[1];
                if (dist[u] + w < dist[v]) {        // relax edge u -> v
                    dist[v] = dist[u] + w;
                    pq.add(new int[]{dist[v], v});
                }
            }
        }
        for (int i = 0; i < V; i++) if (dist[i] == INF) dist[i] = -1;   // unreachable
        return dist;
    }

    static String str(int[] v) {
        return Arrays.stream(v).mapToObj(String::valueOf).collect(Collectors.joining(",", "[", "]"));
    }

    static List<List<int[]>> newGraph(int V) {
        List<List<int[]>> adj = new ArrayList<>();
        for (int i = 0; i < V; i++) adj.add(new ArrayList<>());
        return adj;
    }

    public static void main(String[] args) {
        int V = 5;
        List<List<int[]>> adj = newGraph(V);
        int[][] edges = {{0, 1, 4}, {0, 2, 1}, {2, 1, 2}, {1, 3, 1}, {2, 3, 5}, {3, 4, 3}};
        for (int[] e : edges) {
            adj.get(e[0]).add(new int[]{e[1], e[2]});
            adj.get(e[1]).add(new int[]{e[0], e[2]});
        }
        System.out.println("expected [0,3,1,4,7] vs got " + str(dijkstra(V, adj, 0)));

        List<List<int[]>> adj2 = newGraph(3);
        adj2.get(0).add(new int[]{1, 5});           // vertex 2 unreachable
        System.out.println("expected [0,5,-1] vs got " + str(dijkstra(3, adj2, 0)));
    }
}
