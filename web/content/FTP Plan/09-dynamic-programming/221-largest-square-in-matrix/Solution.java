// #221 Largest Square in Matrix (DP on Grid)
// Approach: dp[i][j] = side of largest all-1 square with bottom-right corner (i, j)
//   = 1 + min(top, left, top-left) if mat[i][j] == 1, else 0. Answer = (max side)^2.
//   Memoization + padded tabulation.
// Time: O(m * n)   Space: O(m * n)
import java.util.Arrays;

public class Solution {
    static int sideMemo(int i, int j, int[][] mat, int[][] memo) {
        if (i < 0 || j < 0 || mat[i][j] == 0) return 0;           // outside or a 0 cell
        if (memo[i][j] != -1) return memo[i][j];
        return memo[i][j] = 1 + Math.min(sideMemo(i - 1, j, mat, memo),
                Math.min(sideMemo(i, j - 1, mat, memo), sideMemo(i - 1, j - 1, mat, memo)));
    }

    static int areaMemo(int[][] mat) {
        int m = mat.length, n = mat[0].length, best = 0;
        int[][] memo = new int[m][n];
        for (int[] row : memo) Arrays.fill(row, -1);
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) best = Math.max(best, sideMemo(i, j, mat, memo));
        return best * best;
    }

    static int areaTab(int[][] mat) {
        int m = mat.length, n = mat[0].length, best = 0;
        int[][] dp = new int[m + 1][n + 1];                       // padding row/col of zeros
        for (int i = 1; i <= m; i++)
            for (int j = 1; j <= n; j++)
                if (mat[i - 1][j - 1] == 1) {
                    // weakest neighbour limits the square
                    dp[i][j] = 1 + Math.min(dp[i - 1][j], Math.min(dp[i][j - 1], dp[i - 1][j - 1]));
                    best = Math.max(best, dp[i][j]);
                }
        return best * best;
    }

    record T(int[][] mat, int expected) {}

    public static void main(String[] args) {
        T[] tests = {
            new T(new int[][]{{1, 0, 1, 0, 0}, {1, 0, 1, 1, 1}, {1, 1, 1, 1, 1}, {1, 0, 0, 1, 0}}, 4),
            new T(new int[][]{{0}}, 0),
            new T(new int[][]{{0, 1}, {1, 0}}, 1),
            new T(new int[][]{{1, 1, 1}, {1, 1, 1}, {1, 1, 1}}, 9),
        };
        for (T t : tests)
            System.out.println("expected " + t.expected() + " vs got memo=" + areaMemo(t.mat())
                    + " tab=" + areaTab(t.mat()));
    }
}
