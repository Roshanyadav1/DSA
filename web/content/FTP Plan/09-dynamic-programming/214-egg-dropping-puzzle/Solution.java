// #214 Egg Dropping Puzzle
// Approach: min-max DP.
//   dp[e][f] = 1 + min_x max(dp[e-1][x-1] (breaks), dp[e][f-x] (survives)),
//   dp[e][0] = 0, dp[1][f] = f. Memoization + tabulation O(k*n^2),
//   plus the "floors covered by m moves" DP: cover[e] += cover[e-1] + 1 per move.
// Time: O(k * n^2) classic, O(k * answer) cover   Space: O(k * n), O(k)
import java.util.Arrays;

public class Solution {
    static int eggMemo(int e, int f, int[][] memo) {
        if (f <= 1 || e == 1) return f;                           // 0/1 floor, or linear scan with 1 egg
        if (memo[e][f] != -1) return memo[e][f];
        int res = Integer.MAX_VALUE;
        for (int x = 1; x <= f; x++)                              // drop from floor x
            res = Math.min(res, 1 + Math.max(eggMemo(e - 1, x - 1, memo), eggMemo(e, f - x, memo)));
        return memo[e][f] = res;
    }

    static int eggTab(int k, int n) {
        int[][] dp = new int[k + 1][n + 1];
        for (int f = 1; f <= n; f++) dp[1][f] = f;                // one egg: try every floor
        for (int e = 2; e <= k; e++)
            for (int f = 1; f <= n; f++) {
                dp[e][f] = Integer.MAX_VALUE;
                for (int x = 1; x <= f; x++)
                    dp[e][f] = Math.min(dp[e][f], 1 + Math.max(dp[e - 1][x - 1], dp[e][f - x]));
            }
        return dp[k][n];
    }

    static int eggMoves(int k, int n) {
        long[] cover = new long[k + 1];                           // cover[e] = floors checkable with m moves
        int m = 0;
        while (cover[k] < n) {
            m++;
            for (int e = k; e >= 1; e--)                          // descending: uses previous move's values
                cover[e] = cover[e] + cover[e - 1] + 1;           // survives-part + breaks-part + this floor
        }
        return m;
    }

    record T(int k, int n, int expected) {}

    public static void main(String[] args) {
        T[] tests = {new T(2, 10, 4), new T(1, 2, 2), new T(2, 6, 3), new T(3, 14, 4),
                     new T(2, 100, 14), new T(3, 0, 0)};
        for (T t : tests) {
            int[][] memo = new int[t.k() + 1][t.n() + 1];
            for (int[] row : memo) Arrays.fill(row, -1);
            System.out.println("k=" + t.k() + " n=" + t.n() + "  expected " + t.expected()
                    + " vs got memo=" + eggMemo(t.k(), t.n(), memo)
                    + " tab=" + eggTab(t.k(), t.n())
                    + " moves=" + eggMoves(t.k(), t.n()));
        }
    }
}
