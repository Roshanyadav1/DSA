// #177 DFS traversal
// Approach: recursive DFS with a visited array (plus an iterative stack version).
// Time: O(V + E)   Space: O(V)
import java.util.*;
import java.util.stream.*;

public class Solution {
    static void dfs(int u, List<List<Integer>> adj, boolean[] visited, List<Integer> order) {
        visited[u] = true;           // mark on entry
        order.add(u);
        for (int v : adj.get(u))
            if (!visited[v]) dfs(v, adj, visited, order);
    }

    static List<Integer> dfsOfGraph(int V, List<List<Integer>> adj) {
        boolean[] visited = new boolean[V];
        List<Integer> order = new ArrayList<>();
        dfs(0, adj, visited, order);
        return order;
    }

    static List<Integer> dfsIterative(int V, List<List<Integer>> adj) {
        boolean[] visited = new boolean[V];
        List<Integer> order = new ArrayList<>();
        Deque<Integer> st = new ArrayDeque<>();
        st.push(0);
        while (!st.isEmpty()) {
            int u = st.pop();
            if (visited[u]) continue;   // a node can be pushed several times; process once
            visited[u] = true;
            order.add(u);
            List<Integer> nb = adj.get(u);
            for (int i = nb.size() - 1; i >= 0; i--)   // reverse so the first neighbour is popped first
                if (!visited[nb.get(i)]) st.push(nb.get(i));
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
        System.out.println("expected [0,2,4,3,1] vs got " + str(dfsOfGraph(5, adj)));
        System.out.println("iterative expected [0,2,4,3,1] vs got " + str(dfsIterative(5, adj)));
    }
}
