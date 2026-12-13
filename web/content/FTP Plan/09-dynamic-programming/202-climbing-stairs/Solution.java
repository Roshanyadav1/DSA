// #202 Climbing Stairs
// Approach: ways to reach step i = ways(i-1) + ways(i-2) (last move was 1 or 2 steps).
//   dp[0] = dp[1] = 1. Memoization, tabulation and O(1)-space versions.
// Time: O(n)   Space: O(n) memo/table, O(1) optimised
import java.util.Arrays;

public class Solution {
    static long waysMemo(int i, long[] memo) {
        if (i <= 1) return 1;                       // step 0 or 1: exactly one way
        if (memo[i] != -1) return memo[i];
        return memo[i] = waysMemo(i - 1, memo) + waysMemo(i - 2, memo);
    }

    static long waysTab(int n) {
        long[] dp = new long[Math.max(n + 1, 2)];
        dp[0] = dp[1] = 1;
        for (int i = 2; i <= n; i++) dp[i] = dp[i - 1] + dp[i - 2];
        return dp[n];
    }

    static long waysOpt(int n) {
        long prev2 = 1, prev1 = 1;                  // dp[0], dp[1]
        for (int i = 2; i <= n; i++) {
            long cur = prev1 + prev2;
            prev2 = prev1;
            prev1 = cur;
        }
        return prev1;
    }

    public static void main(String[] args) {
        long[][] tests = {{3, 3}, {5, 8}, {1, 1}, {2, 2}, {45, 1836311903L}};
        for (long[] t : tests) {
            int n = (int) t[0];
            long expected = t[1];
            long[] memo = new long[n + 1];
            Arrays.fill(memo, -1);
            System.out.println("n=" + n + "  expected " + expected
                    + " vs got memo=" + waysMemo(n, memo)
                    + " tab=" + waysTab(n)
                    + " opt=" + waysOpt(n));
        }
    }
}
