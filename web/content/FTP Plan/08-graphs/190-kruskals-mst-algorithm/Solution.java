// #190 Kruskal's MST algorithm
// Approach: sort edges by weight; take an edge iff it joins two different DSU components.
// Time: O(E log E)   Space: O(V)
import java.util.*;

public class Solution {
    static class DSU {
        int[] p, rnk;

        DSU(int n) {
            p = new int[n];
            rnk = new int[n];
            for (int i = 0; i < n; i++) p[i] = i;
        }

        int find(int x) {
            if (p[x] != x) p[x] = find(p[x]);   // path compression
            return p[x];
        }

        boolean unite(int a, int b) {
            a = find(a); b = find(b);
            if (a == b) return false;                 // same component: edge would form a cycle
            if (rnk[a] < rnk[b]) { int t = a; a = b; b = t; }   // union by rank
            p[b] = a;
            if (rnk[a] == rnk[b]) rnk[a]++;
            return true;
        }
    }

    static int kruskalMST(int V, int[][] input) {   // edges as {u, v, w}
        int[][] edges = input.clone();              // sort a copy of the edge references
        Arrays.sort(edges, (a, b) -> Integer.compare(a[2], b[2]));
        DSU dsu = new DSU(V);
        int total = 0, used = 0;
        for (int[] e : edges) {
            if (dsu.unite(e[0], e[1])) {
                total += e[2];
                if (++used == V - 1) break;           // spanning tree complete
            }
        }
        return total;
    }

    public static void main(String[] args) {
        int[][] e1 = {{0, 1, 2}, {0, 3, 6}, {1, 2, 3}, {1, 3, 8}, {1, 4, 5}, {2, 4, 7}, {3, 4, 9}};
        System.out.println("expected 16 vs got " + kruskalMST(5, e1));
        int[][] e2 = {{0, 1, 5}, {1, 2, 3}, {0, 2, 1}};
        System.out.println("expected 4 vs got " + kruskalMST(3, e2));
    }
}
