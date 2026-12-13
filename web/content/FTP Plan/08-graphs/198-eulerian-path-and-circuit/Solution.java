// #198 Eulerian path and circuit
// Approach: undirected graph. Check: non-isolated vertices connected, and the number of odd-degree
//           vertices is 0 (circuit -> 2) or 2 (path -> 1), else 0. Build it with Hierholzer's
//           algorithm: walk unused edges with a stack, append vertices on pop, reverse.
// Time: O(V + E)   Space: O(V + E)
import java.util.*;
import java.util.stream.*;

public class Solution {
    static class Euler {
        int V, E;
        List<List<int[]>> adj = new ArrayList<>();   // {neighbour, edge id}

        Euler(int V, int[][] edges) {
            this.V = V;
            this.E = edges.length;
            for (int i = 0; i < V; i++) adj.add(new ArrayList<>());
            for (int i = 0; i < E; i++) {
                adj.get(edges[i][0]).add(new int[]{edges[i][1], i});
                adj.get(edges[i][1]).add(new int[]{edges[i][0], i});
            }
        }

        // 2 = Eulerian circuit, 1 = Eulerian path, 0 = neither
        int classify() {
            int start = -1;
            for (int u = 0; u < V; u++) if (!adj.get(u).isEmpty()) { start = u; break; }
            if (start == -1) return 2;                       // no edges
            boolean[] vis = new boolean[V];                  // connectivity of non-isolated vertices
            Deque<Integer> st = new ArrayDeque<>();
            st.push(start); vis[start] = true;
            while (!st.isEmpty()) {
                int u = st.pop();
                for (int[] e : adj.get(u)) if (!vis[e[0]]) { vis[e[0]] = true; st.push(e[0]); }
            }
            int odd = 0;
            for (int u = 0; u < V; u++) {
                if (!adj.get(u).isEmpty() && !vis[u]) return 0;    // edges in two separate components
                if (adj.get(u).size() % 2 != 0) odd++;
            }
            return odd == 0 ? 2 : odd == 2 ? 1 : 0;
        }

        List<Integer> hierholzer() {
            int start = 0;
            for (int u = 0; u < V; u++) if (adj.get(u).size() % 2 != 0) { start = u; break; }   // path must start at an odd vertex
            boolean[] used = new boolean[E];
            int[] ptr = new int[V];                          // next adjacency index to try per vertex
            List<Integer> path = new ArrayList<>();
            Deque<Integer> st = new ArrayDeque<>();
            st.push(start);
            while (!st.isEmpty()) {
                int u = st.peek();
                while (ptr[u] < adj.get(u).size() && used[adj.get(u).get(ptr[u])[1]]) ptr[u]++;   // skip used edges
                if (ptr[u] == adj.get(u).size()) {           // stuck: u is final at this position
                    path.add(u);
                    st.pop();
                } else {
                    int[] e = adj.get(u).get(ptr[u]);
                    used[e[1]] = true;
                    st.push(e[0]);
                }
            }
            Collections.reverse(path);
            return path;
        }
    }

    static String str(List<Integer> v) {
        return v.stream().map(String::valueOf).collect(Collectors.joining(" "));
    }

    public static void main(String[] args) {
        Euler g1 = new Euler(3, new int[][]{{0, 1}, {1, 2}, {2, 0}});
        System.out.println("expected 2 vs got " + g1.classify() + ", circuit expected 0 1 2 0 vs got " + str(g1.hierholzer()));
        Euler g2 = new Euler(4, new int[][]{{0, 1}, {1, 2}, {2, 0}, {0, 3}});
        System.out.println("expected 1 vs got " + g2.classify() + ", path expected 0 1 2 0 3 vs got " + str(g2.hierholzer()));
        Euler g3 = new Euler(4, new int[][]{{0, 1}, {0, 2}, {0, 3}});
        System.out.println("expected 0 vs got " + g3.classify());   // star: 4 odd-degree vertices
    }
}
