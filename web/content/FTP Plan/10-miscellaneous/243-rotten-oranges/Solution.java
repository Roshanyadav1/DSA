// #243 Rotten Oranges (Graph BFS variation)
// Approach: Multi-source BFS. Enqueue all rotten cells at minute 0, count fresh ones, then
//           expand level by level (one level = one minute) rotting 4-neighbours.
// Time    : O(m * n)
// Space   : O(m * n) for the queue
import java.util.ArrayDeque;
import java.util.Queue;

public class Solution {
    static int orangesRotting(int[][] input) {
        int m = input.length, n = input[0].length, fresh = 0;
        int[][] grid = new int[m][];                  // copy so the caller's grid is untouched
        for (int r = 0; r < m; r++) grid[r] = input[r].clone();
        Queue<int[]> q = new ArrayDeque<>();
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 2) q.add(new int[]{r, c});   // every rotten orange is a source
                else if (grid[r][c] == 1) fresh++;
            }

        final int[] dr = {-1, 1, 0, 0}, dc = {0, 0, -1, 1};
        int minutes = 0;
        while (!q.isEmpty() && fresh > 0) {               // stop once nothing is fresh
            for (int s = q.size(); s > 0; s--) {          // one BFS level = one minute
                int[] cell = q.poll();
                for (int d = 0; d < 4; d++) {
                    int nr = cell[0] + dr[d], nc = cell[1] + dc[d];
                    if (nr < 0 || nr >= m || nc < 0 || nc >= n || grid[nr][nc] != 1) continue;
                    grid[nr][nc] = 2;                     // rot it (also acts as visited)
                    fresh--;
                    q.add(new int[]{nr, nc});
                }
            }
            minutes++;
        }
        return fresh == 0 ? minutes : -1;
    }

    public static void main(String[] args) {
        System.out.println("expected 4  vs got " + orangesRotting(new int[][]{{2, 1, 1}, {1, 1, 0}, {0, 1, 1}}));
        System.out.println("expected -1 vs got " + orangesRotting(new int[][]{{2, 1, 1}, {0, 1, 1}, {1, 0, 1}}));
        System.out.println("expected 0  vs got " + orangesRotting(new int[][]{{0, 2}}));
    }
}
