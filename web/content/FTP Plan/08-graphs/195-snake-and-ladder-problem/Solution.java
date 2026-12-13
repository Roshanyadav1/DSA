// #195 Snake and ladder problem
// Approach: BFS over board cells; from cell c the next nodes are c+1..c+6 after applying any snake
//           or ladder. Each BFS level is one throw.
// Time: O(cells * 6)   Space: O(cells)
import java.util.*;

public class Solution {
    static int minThrow(int N, int[] arr) {
        return minThrow(N, arr, 30);
    }

    static int minThrow(int N, int[] arr, int cells) {
        int[] jump = new int[cells + 1];
        for (int i = 0; i <= cells; i++) jump[i] = i;   // default: no jump
        for (int i = 0; i < N; i++) jump[arr[2 * i]] = arr[2 * i + 1];
        int[] dist = new int[cells + 1];
        Arrays.fill(dist, -1);
        Deque<Integer> q = new ArrayDeque<>();
        dist[1] = 0;
        q.add(1);
        while (!q.isEmpty()) {
            int c = q.poll();
            if (c == cells) return dist[c];
            for (int d = 1; d <= 6 && c + d <= cells; d++) {
                int nxt = jump[c + d];                  // follow snake/ladder before marking visited
                if (dist[nxt] == -1) {
                    dist[nxt] = dist[c] + 1;
                    q.add(nxt);
                }
            }
        }
        return -1;
    }

    public static void main(String[] args) {
        int[] arr = {3, 22, 5, 8, 11, 26, 20, 29, 17, 4, 19, 7, 27, 1, 21, 9};
        System.out.println("expected 3 vs got " + minThrow(8, arr));
        System.out.println("expected 5 vs got " + minThrow(0, new int[0]));   // plain board: 29 steps / 6 -> 5 throws
    }
}
