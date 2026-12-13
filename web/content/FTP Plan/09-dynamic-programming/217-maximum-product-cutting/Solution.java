// #217 Maximum Product Cutting (Integer Break)
// Approach: dp[i] = max over first piece j of j * max(i - j, dp[i - j]) (rest uncut or cut),
//   dp[1] = 1. Memoization + tabulation + O(log n) "use as many 3s" rule for comparison.
// Time: O(n^2)   Space: O(n)
import java.util.Arrays;

public class Solution {
    static long cutMemo(int i, long[] memo) {
        if (i <= 2) return 1;                                     // 1 -> helper value, 2 -> 1*1
        if (memo[i] != -1) return memo[i];
        long best = 0;
        for (int j = 1; j < i; j++)
            best = Math.max(best, j * Math.max((long) (i - j), cutMemo(i - j, memo))); // rest uncut vs cut
        return memo[i] = best;
    }

    static long cutTab(int n) {
        long[] dp = new long[Math.max(n + 1, 3)];
        dp[1] = 1;
        dp[2] = 1;
        for (int i = 3; i <= n; i++)
            for (int j = 1; j < i; j++)
                dp[i] = Math.max(dp[i], j * Math.max((long) (i - j), dp[i - j]));
        return dp[n];
    }

    static long cutMath(int n) {
        if (n <= 3) return n - 1;                                 // forced cut: 2->1, 3->2
        long prod = 1;
        while (n > 4) { prod *= 3; n -= 3; }                      // take 3s while > 4 left
        return prod * n;                                          // remaining 2, 3 or 4 (4 = 2*2)
    }

    public static void main(String[] args) {
        long[][] tests = {{10, 36}, {2, 1}, {3, 2}, {8, 18}, {58, 1549681956L}};
        for (long[] t : tests) {
            int n = (int) t[0];
            long expected = t[1];
            long[] memo = new long[n + 1];
            Arrays.fill(memo, -1);
            System.out.println("n=" + n + "  expected " + expected + " vs got memo=" + cutMemo(n, memo)
                    + " tab=" + cutTab(n) + " math=" + cutMath(n));
        }
    }
}
