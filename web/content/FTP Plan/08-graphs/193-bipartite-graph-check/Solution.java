// #193 Bipartite graph check
// Approach: BFS 2-colouring from every uncoloured vertex; neighbours get the opposite colour, and
//           an edge with equal colours at both ends (odd cycle) means not bipartite.
// Time: O(V + E)   Space: O(V)
import java.util.*;

public class Solution {
    static boolean isBipartite(int[][] graph) {
        int n = graph.length;
        int[] color = new int[n];
        Arrays.fill(color, -1);
        for (int s = 0; s < n; s++) {
            if (color[s] != -1) continue;         // already coloured in an earlier component
            color[s] = 0;
            Deque<Integer> q = new ArrayDeque<>();
            q.add(s);
            while (!q.isEmpty()) {
                int u = q.poll();
                for (int v : graph[u]) {
                    if (color[v] == -1) {
                        color[v] = 1 - color[u];  // forced to the opposite side
                        q.add(v);
                    } else if (color[v] == color[u]) {
                        return false;             // edge inside one set
                    }
                }
            }
        }
        return true;
    }

    public static void main(String[] args) {
        System.out.println("expected true vs got " + isBipartite(new int[][]{{1, 3}, {0, 2}, {1, 3}, {0, 2}}));
        System.out.println("expected false vs got " + isBipartite(new int[][]{{1, 2, 3}, {0, 2}, {0, 1, 3}, {0, 2}}));
    }
}
