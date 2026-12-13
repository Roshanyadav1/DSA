// #192 Course schedule problem
// Approach: edge b -> a for each [a, b]; Kahn's topological sort. All courses can be finished iff
//           every course gets taken (no cycle). The order answers Course Schedule II.
// Time: O(V + E)   Space: O(V + E)
import java.util.*;
import java.util.stream.*;

public class Solution {
    static List<Integer> findOrder(int n, int[][] prereq) {
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < n; i++) adj.add(new ArrayList<>());
        int[] indeg = new int[n];
        List<Integer> order = new ArrayList<>();
        for (int[] p : prereq) { adj.get(p[1]).add(p[0]); indeg[p[0]]++; }   // b must come before a
        Deque<Integer> q = new ArrayDeque<>();
        for (int i = 0; i < n; i++) if (indeg[i] == 0) q.add(i);
        while (!q.isEmpty()) {
            int u = q.poll();
            order.add(u);
            for (int v : adj.get(u)) if (--indeg[v] == 0) q.add(v);   // v's prerequisites all done
        }
        if (order.size() < n) return new ArrayList<>();               // cycle: impossible
        return order;
    }

    static boolean canFinish(int n, int[][] prereq) {
        return findOrder(n, prereq).size() == n;
    }

    static String str(List<Integer> v) {
        return v.stream().map(String::valueOf).collect(Collectors.joining(",", "[", "]"));
    }

    public static void main(String[] args) {
        int[][] p1 = {{1, 0}, {2, 0}, {3, 1}, {3, 2}};
        int[][] p2 = {{1, 0}, {0, 1}};
        System.out.println("expected true vs got " + canFinish(4, p1));
        System.out.println("order expected [0,1,2,3] vs got " + str(findOrder(4, p1)));
        System.out.println("expected false vs got " + canFinish(2, p2));
    }
}
