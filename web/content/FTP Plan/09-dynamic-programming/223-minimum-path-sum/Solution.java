// #223 Minimum Path Sum (Grid DP)
// Approach: dp[i][j] = grid[i][j] + min(dp[i-1][j], dp[i][j-1]); first row/col are prefix sums.
//   Memoization, 2D tabulation and 1D rolling row.
// Time: O(m * n)   Space: O(m * n) 2D, O(n) 1D
import java.util.Arrays;

public class Solution {
    static final int INF = 1_000_000_000;

    static int pathMemo(int i, int j, int[][] g, int[][] memo) {
        if (i < 0 || j < 0) return INF;                           // outside the grid
        if (i == 0 && j == 0) return g[0][0];
        if (memo[i][j] != -1) return memo[i][j];
        return memo[i][j] = g[i][j] + Math.min(pathMemo(i - 1, j, g, memo), pathMemo(i, j - 1, g, memo));
    }

    static int pathTab(int[][] g) {
        int m = g.length, n = g[0].length;
        int[][] dp = new int[m][n];
        dp[0][0] = g[0][0];
        for (int j = 1; j < n; j++) dp[0][j] = dp[0][j - 1] + g[0][j]; // first row: only from left
        for (int i = 1; i < m; i++) dp[i][0] = dp[i - 1][0] + g[i][0]; // first col: only from top
        for (int i = 1; i < m; i++)
            for (int j = 1; j < n; j++) dp[i][j] = g[i][j] + Math.min(dp[i - 1][j], dp[i][j - 1]);
        return dp[m - 1][n - 1];
    }

    static int pathRow(int[][] g) {
        int m = g.length, n = g[0].length;
        int[] row = new int[n];
        Arrays.fill(row, INF);
        row[0] = 0;                                               // virtual cell above (0,0)
        for (int i = 0; i < m; i++) {
            row[0] += g[i][0];
            for (int j = 1; j < n; j++) row[j] = g[i][j] + Math.min(row[j], row[j - 1]); // row[j] = top
        }
        return row[n - 1];
    }

    record T(int[][] g, int expected) {}

    public static void main(String[] args) {
        T[] tests = {
            new T(new int[][]{{1, 3, 1}, {1, 5, 1}, {4, 2, 1}}, 7),
            new T(new int[][]{{1, 2, 3}, {4, 5, 6}}, 12),
            new T(new int[][]{{5}}, 5),
            new T(new int[][]{{1}, {2}, {3}}, 6),
        };
        for (T t : tests) {
            int[][] memo = new int[t.g().length][t.g()[0].length];
            for (int[] row : memo) Arrays.fill(row, -1);
            System.out.println("expected " + t.expected() + " vs got memo="
                    + pathMemo(t.g().length - 1, t.g()[0].length - 1, t.g(), memo)
                    + " tab=" + pathTab(t.g()) + " row=" + pathRow(t.g()));
        }
    }
}
