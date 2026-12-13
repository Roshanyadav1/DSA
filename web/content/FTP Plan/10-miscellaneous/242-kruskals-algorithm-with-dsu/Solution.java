// #242 Kruskal's Algorithm with DSU
// Approach: Sort edges by weight; greedily take each edge whose endpoints are in different
//           DSU components (unite succeeds = no cycle). Stop after V-1 edges.
// Time    : O(E log E)
// Space   : O(V + E)
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.List;

public class Solution {
    static class DSU {
        final int[] parent, sz;

        DSU(int n) {
            parent = new int[n];
            sz = new int[n];
            for (int i = 0; i < n; i++) { parent[i] = i; sz[i] = 1; }
        }

        int find(int x) { return parent[x] == x ? x : (parent[x] = find(parent[x])); }

        boolean unite(int a, int b) {
            a = find(a);
            b = find(b);
            if (a == b) return false;            // same component -> edge would form a cycle
            if (sz[a] < sz[b]) { int t = a; a = b; b = t; }
            parent[b] = a;
            sz[a] += sz[b];
            return true;
        }
    }

    record Edge(int u, int v, int w) {}

    // Returns MST weight, or -1 if the graph is disconnected. Fills 'chosen' with MST edges.
    static long kruskal(int V, Edge[] input, List<Edge> chosen) {
        Edge[] edges = input.clone();
        Arrays.sort(edges, Comparator.comparingInt(Edge::w));
        DSU dsu = new DSU(V);
        long total = 0;
        chosen.clear();
        for (Edge e : edges) {
            if (dsu.unite(e.u(), e.v())) {           // cheapest edge joining two components
                total += e.w();
                chosen.add(e);
                if (chosen.size() == V - 1) break;   // tree complete
            }
        }
        return chosen.size() == V - 1 ? total : -1;
    }

    public static void main(String[] args) {
        List<Edge> chosen = new ArrayList<>();
        long w = kruskal(4, new Edge[]{new Edge(0, 1, 10), new Edge(0, 2, 6), new Edge(0, 3, 5),
                new Edge(1, 3, 15), new Edge(2, 3, 4)}, chosen);
        System.out.println("MST weight: expected 19 vs got " + w);
        StringBuilder sb = new StringBuilder("MST edges : expected (2,3,4) (0,3,5) (0,1,10) vs got");
        for (Edge e : chosen) sb.append(" (").append(e.u()).append(",").append(e.v()).append(",").append(e.w()).append(")");
        System.out.println(sb);

        long w2 = kruskal(4, new Edge[]{new Edge(0, 1, 1), new Edge(2, 3, 2)}, chosen);   // two separate components
        System.out.println("disconnected: expected -1 vs got " + w2);
    }
}
