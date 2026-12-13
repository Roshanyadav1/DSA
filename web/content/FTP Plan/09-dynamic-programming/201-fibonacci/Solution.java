// #201 Fibonacci (DP approach)
// Approach: dp[i] = dp[i-1] + dp[i-2], dp[0] = 0, dp[1] = 1.
//   Shown three ways: memoization (top-down), tabulation (bottom-up),
//   and space-optimised tabulation with two rolling variables.
// Time: O(n)   Space: O(n) memo/table, O(1) optimised
import java.util.Arrays;

public class Solution {
    // 1) Memoization: plain recursion + cache
    static long fibMemo(int n, long[] memo) {
        if (n <= 1) return n;                       // base cases F(0)=0, F(1)=1
        if (memo[n] != -1) return memo[n];          // already solved
        return memo[n] = fibMemo(n - 1, memo) + fibMemo(n - 2, memo);
    }

    // 2) Tabulation: fill dp[0..n] left to right
    static long fibTab(int n) {
        if (n <= 1) return n;
        long[] dp = new long[n + 1];
        dp[0] = 0;
        dp[1] = 1;
        for (int i = 2; i <= n; i++) dp[i] = dp[i - 1] + dp[i - 2];
        return dp[n];
    }

    // 3) Space-optimised: only the last two values are needed
    static long fibOpt(int n) {
        if (n <= 1) return n;
        long prev2 = 0, prev1 = 1;
        for (int i = 2; i <= n; i++) {
            long cur = prev1 + prev2;
            prev2 = prev1;                          // slide the window forward
            prev1 = cur;
        }
        return prev1;
    }

    public static void main(String[] args) {
        long[][] tests = {{10, 55}, {0, 0}, {1, 1}, {6, 8}, {50, 12586269025L}};
        for (long[] t : tests) {
            int n = (int) t[0];
            long expected = t[1];
            long[] memo = new long[n + 1];
            Arrays.fill(memo, -1);
            System.out.println("n=" + n + "  expected " + expected
                    + " vs got memo=" + fibMemo(n, memo)
                    + " tab=" + fibTab(n)
                    + " opt=" + fibOpt(n));
        }
    }
}
