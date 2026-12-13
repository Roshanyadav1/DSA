// #200 Network delay time (Dijkstra variant)
// Approach: Dijkstra from k gives the time each node first receives the signal; the answer is the
//           maximum of those times, or -1 if some node is unreachable.
// Time: O(E log V)   Space: O(V + E)
import java.util.*;

public class Solution {
    static int networkDelayTime(int[][] times, int n, int k) {
        List<List<int[]>> adj = new ArrayList<>();           // nodes are 1-indexed
        for (int i = 0; i <= n; i++) adj.add(new ArrayList<>());
        for (int[] t : times) adj.get(t[0]).add(new int[]{t[1], t[2]});
        final int INF = Integer.MAX_VALUE;
        int[] dist = new int[n + 1];
        Arrays.fill(dist, INF);
        PriorityQueue<int[]> pq = new PriorityQueue<>((a, b) -> Integer.compare(a[0], b[0]));   // {dist, node}
        dist[k] = 0;
        pq.add(new int[]{0, k});
        while (!pq.isEmpty()) {
            int[] top = pq.poll();
            int d = top[0], u = top[1];
            if (d > dist[u]) continue;                       // stale entry
            for (int[] e : adj.get(u)) {
                int v = e[0], w = e[1];
                if (d + w < dist[v]) {
                    dist[v] = d + w;
                    pq.add(new int[]{dist[v], v});
                }
            }
        }
        int ans = 0;
        for (int i = 1; i <= n; i++) {
            if (dist[i] == INF) return -1;                   // someone never gets the signal
            ans = Math.max(ans, dist[i]);
        }
        return ans;
    }

    public static void main(String[] args) {
        System.out.println("expected 2 vs got " + networkDelayTime(new int[][]{{2, 1, 1}, {2, 3, 1}, {3, 4, 1}}, 4, 2));
        System.out.println("expected 1 vs got " + networkDelayTime(new int[][]{{1, 2, 1}}, 2, 1));
        System.out.println("expected -1 vs got " + networkDelayTime(new int[][]{{1, 2, 1}}, 2, 2));
    }
}
