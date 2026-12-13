// #187 Bellman-Ford algorithm
// Approach: relax every edge V-1 times (a simple shortest path has at most V-1 edges); if a V-th
//           pass still relaxes an edge, there is a reachable negative cycle.
// Time: O(V * E)   Space: O(V)
import java.util.*;
import java.util.stream.*;

public class Solution {
    static int[] bellmanFord(int V, int[][] edges, int src) {
        final int INF = (int) 1e8;
        int[] dist = new int[V];
        Arrays.fill(dist, INF);
        dist[src] = 0;
        for (int round = 0; round < V - 1; round++) {
            boolean changed = false;
            for (int[] e : edges) {
                int u = e[0], v = e[1], w = e[2];
                if (dist[u] != INF && dist[u] + w < dist[v]) {   // never relax from an unreachable node
                    dist[v] = dist[u] + w;
                    changed = true;
                }
            }
            if (!changed) break;                                 // already optimal
        }
        for (int[] e : edges)                                    // V-th pass: detect negative cycle
            if (dist[e[0]] != INF && dist[e[0]] + e[2] < dist[e[1]]) return new int[]{-1};
        return dist;
    }

    static String str(int[] v) {
        return Arrays.stream(v).mapToObj(String::valueOf).collect(Collectors.joining(",", "[", "]"));
    }

    public static void main(String[] args) {
        int[][] e1 = {{0, 1, -1}, {0, 2, 4}, {1, 2, 3}, {1, 3, 2},
                      {1, 4, 2}, {3, 2, 5}, {3, 1, 1}, {4, 3, -3}};
        System.out.println("expected [0,-1,2,-2,1] vs got " + str(bellmanFord(5, e1, 0)));

        int[][] e2 = {{0, 1, 1}, {1, 2, -1}, {2, 1, -1}};
        System.out.println("expected [-1] vs got " + str(bellmanFord(3, e2, 0)));
    }
}
