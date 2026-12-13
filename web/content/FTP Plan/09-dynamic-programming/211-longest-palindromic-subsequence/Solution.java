// #211 Longest Palindromic Subsequence
// Approach: interval DP. dp[i][j] = LPS in s[i..j].
//   s[i]==s[j] -> dp[i+1][j-1] + 2, else max(dp[i+1][j], dp[i][j-1]); dp[i][i] = 1.
//   Fill i from n-1 down, j from i+1 up. Memoization + tabulation.
// Time: O(n^2)   Space: O(n^2)
import java.util.Arrays;

public class Solution {
    static int lpsMemo(int i, int j, String s, int[][] memo) {
        if (i > j) return 0;                                      // empty interval
        if (i == j) return 1;                                     // single char
        if (memo[i][j] != -1) return memo[i][j];
        if (s.charAt(i) == s.charAt(j)) return memo[i][j] = 2 + lpsMemo(i + 1, j - 1, s, memo);
        return memo[i][j] = Math.max(lpsMemo(i + 1, j, s, memo), lpsMemo(i, j - 1, s, memo));
    }

    static int lpsTab(String s) {
        int n = s.length();
        int[][] dp = new int[n][n];
        for (int i = n - 1; i >= 0; i--) {                        // shorter intervals (larger i) first
            dp[i][i] = 1;
            for (int j = i + 1; j < n; j++) {
                if (s.charAt(i) == s.charAt(j)) dp[i][j] = (i + 1 <= j - 1 ? dp[i + 1][j - 1] : 0) + 2;
                else dp[i][j] = Math.max(dp[i + 1][j], dp[i][j - 1]);
            }
        }
        return dp[0][n - 1];
    }

    record T(String s, int expected) {}

    public static void main(String[] args) {
        T[] tests = {new T("bbbab", 4), new T("cbbd", 2), new T("a", 1), new T("abcde", 1), new T("agbdba", 5)};
        for (T t : tests) {
            int[][] memo = new int[t.s().length()][t.s().length()];
            for (int[] row : memo) Arrays.fill(row, -1);
            System.out.println(t.s() + "  expected " + t.expected() + " vs got memo="
                    + lpsMemo(0, t.s().length() - 1, t.s(), memo) + " tab=" + lpsTab(t.s()));
        }
    }
}
