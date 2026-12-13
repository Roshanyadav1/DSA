// #118 Rat in a maze
// Approach: DFS + backtracking from (0,0); try moves in "DLRU" order so paths come out sorted;
//           mark a cell visited while it is on the current path, unmark when returning.
// Time: O(3^(n^2)) worst case   Space: O(n^2) visited + recursion
import java.util.ArrayList;
import java.util.List;

public class Solution {
    static final String DIRS = "DLRU";
    static final int[] DR = {1, 0, 0, -1};
    static final int[] DC = {0, -1, 1, 0};

    static void dfs(int r, int c, int[][] maze, boolean[][] vis, StringBuilder path, List<String> out) {
        int n = maze.length;
        if (r == n - 1 && c == n - 1) {        // reached destination
            out.add(path.toString());
            return;
        }
        vis[r][c] = true;                       // on the current path
        for (int d = 0; d < 4; d++) {
            int nr = r + DR[d], nc = c + DC[d];
            if (nr < 0 || nc < 0 || nr >= n || nc >= n) continue;
            if (maze[nr][nc] == 0 || vis[nr][nc]) continue;
            path.append(DIRS.charAt(d));
            dfs(nr, nc, maze, vis, path, out);
            path.deleteCharAt(path.length() - 1);
        }
        vis[r][c] = false;                      // backtrack: free the cell for other paths
    }

    static List<String> findPaths(int[][] maze) {
        int n = maze.length;
        List<String> out = new ArrayList<>();
        if (maze[0][0] == 0 || maze[n - 1][n - 1] == 0) return out;
        dfs(0, 0, maze, new boolean[n][n], new StringBuilder(), out);
        return out;
    }

    static String join(List<String> v) {
        return v.isEmpty() ? "(none)" : String.join(" ", v);
    }

    public static void main(String[] args) {
        int[][] m1 = {{1, 0, 0, 0}, {1, 1, 0, 1}, {1, 1, 0, 0}, {0, 1, 1, 1}};
        int[][] m2 = {{1, 0}, {1, 0}};
        System.out.println("maze 1: expected DDRDRR DRDDRR vs got " + join(findPaths(m1)));
        System.out.println("maze 2: expected (none) vs got " + join(findPaths(m2)));
    }
}
