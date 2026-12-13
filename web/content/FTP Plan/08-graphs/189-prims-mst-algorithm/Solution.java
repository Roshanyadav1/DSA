// #189 Prim's MST algorithm
// Approach: grow one tree from vertex 0, always adding the cheapest edge leaving it (min-heap of
//           (weight, vertex)); skip vertices already in the tree. Correct by the cut property.
// Time: O(E log V)   Space: O(V + E)
import java.util.*;

public class Solution {
    // adj.get(u) holds {v, w} pairs
    static int primMST(int V, List<List<int[]>> adj) {
        boolean[] inMST = new boolean[V];
        PriorityQueue<int[]> pq = new PriorityQueue<>((a, b) -> Integer.compare(a[0], b[0]));   // {weight, vertex}
        pq.add(new int[]{0, 0});              // (edge weight to reach it, vertex)
        int total = 0;
        while (!pq.isEmpty()) {
            int[] top = pq.poll();
            int w = top[0], u = top[1];
            if (inMST[u]) continue;           // stale: u was already added more cheaply
            inMST[u] = true;
            total += w;
            for (int[] edge : adj.get(u))
                if (!inMST[edge[0]]) pq.add(new int[]{edge[1], edge[0]});   // key is the edge weight, not a path length
        }
        return total;
    }

    static List<List<int[]>> build(int V, int[][] edges) {
        List<List<int[]>> adj = new ArrayList<>();
        for (int i = 0; i < V; i++) adj.add(new ArrayList<>());
        for (int[] e : edges) {
            adj.get(e[0]).add(new int[]{e[1], e[2]});
            adj.get(e[1]).add(new int[]{e[0], e[2]});
        }
        return adj;
    }

    public static void main(String[] args) {
        int[][] edges = {{0, 1, 2}, {0, 3, 6}, {1, 2, 3}, {1, 3, 8}, {1, 4, 5}, {2, 4, 7}, {3, 4, 9}};
        System.out.println("expected 16 vs got " + primMST(5, build(5, edges)));

        int[][] edges2 = {{0, 1, 5}, {1, 2, 3}, {0, 2, 1}};
        System.out.println("expected 4 vs got " + primMST(3, build(3, edges2)));
    }
}
