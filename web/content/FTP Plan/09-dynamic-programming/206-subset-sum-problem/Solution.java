// #206 Subset Sum Problem
// Approach: boolean 0/1 knapsack.
//   dp[i][s] = dp[i-1][s] || dp[i-1][s - arr[i-1]], dp[i][0] = true.
//   Memoization + 2D tabulation + 1D tabulation (sum loop descending).
// Time: O(n * sum)   Space: O(n * sum) 2D, O(sum) 1D
import java.util.Arrays;

public class Solution {
    // memo values: -1 unknown, 0 false, 1 true
    static boolean subsetMemo(int i, int s, int[] a, int[][] memo) {
        if (s == 0) return true;                                  // empty subset completes it
        if (i == a.length) return false;                          // no elements left
        if (memo[i][s] != -1) return memo[i][s] == 1;
        boolean ok = subsetMemo(i + 1, s, a, memo);               // skip a[i]
        if (!ok && a[i] <= s) ok = subsetMemo(i + 1, s - a[i], a, memo); // take a[i]
        memo[i][s] = ok ? 1 : 0;
        return ok;
    }

    static boolean subset2D(int[] a, int sum) {
        int n = a.length;
        boolean[][] dp = new boolean[n + 1][sum + 1];
        for (int i = 0; i <= n; i++) dp[i][0] = true;             // sum 0 always reachable
        for (int i = 1; i <= n; i++)
            for (int s = 1; s <= sum; s++) {
                dp[i][s] = dp[i - 1][s];
                if (a[i - 1] <= s && dp[i - 1][s - a[i - 1]]) dp[i][s] = true;
            }
        return dp[n][sum];
    }

    static boolean subset1D(int[] a, int sum) {
        boolean[] dp = new boolean[sum + 1];
        dp[0] = true;
        for (int x : a)
            for (int s = sum; s >= x; s--)                        // descending: each element once
                if (dp[s - x]) dp[s] = true;
        return dp[sum];
    }

    record T(int[] a, int sum, boolean expected) {}

    public static void main(String[] args) {
        T[] tests = {
            new T(new int[]{3, 34, 4, 12, 5, 2}, 9, true),
            new T(new int[]{3, 34, 4, 12, 5, 2}, 30, false),
            new T(new int[]{1, 2, 3}, 0, true),
            new T(new int[]{2, 4, 6}, 5, false),
        };
        for (T t : tests) {
            int[][] memo = new int[t.a().length][t.sum() + 1];
            for (int[] row : memo) Arrays.fill(row, -1);
            System.out.println("sum=" + t.sum() + "  expected " + t.expected()
                    + " vs got memo=" + subsetMemo(0, t.sum(), t.a(), memo)
                    + " 2D=" + subset2D(t.a(), t.sum())
                    + " 1D=" + subset1D(t.a(), t.sum()));
        }
    }
}
