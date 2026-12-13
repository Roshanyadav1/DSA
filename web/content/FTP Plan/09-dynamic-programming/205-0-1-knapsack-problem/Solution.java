// #205 0/1 Knapsack Problem
// Approach: take-or-skip DP.
//   dp[i][w] = max(dp[i-1][w], val[i-1] + dp[i-1][w - wt[i-1]]).
//   Memoization, 2D tabulation and 1D tabulation (capacity loop reversed).
// Time: O(n * W)   Space: O(n * W) 2D, O(W) 1D
import java.util.Arrays;

public class Solution {
    // f(i, w): best value using items i..n-1 with capacity w
    static int knapMemo(int i, int w, int[] wt, int[] val, int[][] memo) {
        if (i == wt.length || w == 0) return 0;
        if (memo[i][w] != -1) return memo[i][w];
        int res = knapMemo(i + 1, w, wt, val, memo);                       // skip item i
        if (wt[i] <= w) res = Math.max(res, val[i] + knapMemo(i + 1, w - wt[i], wt, val, memo)); // take it
        return memo[i][w] = res;
    }

    static int knap2D(int[] wt, int[] val, int W) {
        int n = wt.length;
        int[][] dp = new int[n + 1][W + 1];                                // row 0 = no items
        for (int i = 1; i <= n; i++)
            for (int w = 0; w <= W; w++) {
                dp[i][w] = dp[i - 1][w];                                   // skip item i-1
                if (wt[i - 1] <= w) dp[i][w] = Math.max(dp[i][w], val[i - 1] + dp[i - 1][w - wt[i - 1]]);
            }
        return dp[n][W];
    }

    static int knap1D(int[] wt, int[] val, int W) {
        int[] dp = new int[W + 1];
        for (int i = 0; i < wt.length; i++)
            for (int w = W; w >= wt[i]; w--)                               // reverse: dp[w-wt] is still the old row
                dp[w] = Math.max(dp[w], val[i] + dp[w - wt[i]]);
        return dp[W];
    }

    record T(int[] wt, int[] val, int W, int expected) {}

    public static void main(String[] args) {
        T[] tests = {
            new T(new int[]{1, 3, 4, 5}, new int[]{1, 4, 5, 7}, 7, 9),
            new T(new int[]{4, 5, 1}, new int[]{1, 2, 3}, 4, 3),
            new T(new int[]{5}, new int[]{10}, 4, 0),
        };
        for (T t : tests) {
            int[][] memo = new int[t.wt().length][t.W() + 1];
            for (int[] row : memo) Arrays.fill(row, -1);
            System.out.println("W=" + t.W() + "  expected " + t.expected()
                    + " vs got memo=" + knapMemo(0, t.W(), t.wt(), t.val(), memo)
                    + " 2D=" + knap2D(t.wt(), t.val(), t.W())
                    + " 1D=" + knap1D(t.wt(), t.val(), t.W()));
        }
    }
}
