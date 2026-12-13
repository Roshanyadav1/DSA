// #176 BFS traversal
// Approach: queue + visited array; mark a node visited when it is pushed so it is queued once.
// Time: O(V + E)   Space: O(V)
import java.util.*;
import java.util.stream.*;

public class Solution {
    static List<Integer> bfsOfGraph(int V, List<List<Integer>> adj) {
        List<Integer> order = new ArrayList<>();
        boolean[] visited = new boolean[V];
        Deque<Integer> q = new ArrayDeque<>();
        visited[0] = true;
        q.add(0);
        while (!q.isEmpty()) {
            int u = q.poll();
            order.add(u);
            for (int v : adj.get(u)) {
                if (!visited[v]) {
                    visited[v] = true;   // mark on push, not on pop
                    q.add(v);
                }
            }
        }
        return order;
    }

    static String str(List<Integer> v) {
        return v.stream().map(String::valueOf).collect(Collectors.joining(",", "[", "]"));
    }

    static List<List<Integer>> graph(int[][] rows) {
        List<List<Integer>> adj = new ArrayList<>();
        for (int[] r : rows) adj.add(Arrays.stream(r).boxed().collect(Collectors.toList()));
        return adj;
    }

    public static void main(String[] args) {
        List<List<Integer>> adj = graph(new int[][]{{2, 3, 1}, {0}, {0, 4}, {0}, {2}});
        System.out.println("expected [0,2,3,1,4] vs got " + str(bfsOfGraph(5, adj)));

        List<List<Integer>> adj2 = graph(new int[][]{{1, 2}, {0, 2, 3}, {0, 1, 3}, {1, 2}});
        System.out.println("expected [0,1,2,3] vs got " + str(bfsOfGraph(4, adj2)));
    }
}
