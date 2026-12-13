// #183 Rotten oranges problem
// Approach: multi-source BFS from all rotten oranges; each BFS level is one minute.
// Time: O(m*n)   Space: O(m*n)
import java.util.*;

public class Solution {
    static int orangesRotting(int[][] input) {
        int m = input.length, n = input[0].length, fresh = 0, minutes = 0;
        int[][] grid = new int[m][];                // copy: caller's grid is untouched
        for (int i = 0; i < m; i++) grid[i] = input[i].clone();
        Deque<int[]> q = new ArrayDeque<>();
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 2) q.add(new int[]{r, c});   // every rotten orange is a source
                else if (grid[r][c] == 1) fresh++;
            }
        int[] dr = {-1, 1, 0, 0}, dc = {0, 0, -1, 1};
        while (!q.isEmpty() && fresh > 0) {              // stop as soon as nothing is fresh
            int sz = q.size();
            for (int i = 0; i < sz; i++) {               // process exactly one minute
                int[] cur = q.poll();
                for (int d = 0; d < 4; d++) {
                    int nr = cur[0] + dr[d], nc = cur[1] + dc[d];
                    if (nr < 0 || nc < 0 || nr >= m || nc >= n || grid[nr][nc] != 1) continue;
                    grid[nr][nc] = 2;
                    fresh--;
                    q.add(new int[]{nr, nc});
                }
            }
            minutes++;
        }
        return fresh == 0 ? minutes : -1;
    }

    public static void main(String[] args) {
        System.out.println("expected 4 vs got " + orangesRotting(new int[][]{{2, 1, 1}, {1, 1, 0}, {0, 1, 1}}));
        System.out.println("expected -1 vs got " + orangesRotting(new int[][]{{2, 1, 1}, {0, 1, 1}, {1, 0, 1}}));
        System.out.println("expected 0 vs got " + orangesRotting(new int[][]{{0, 2}}));
    }
}
