// #66 Longest Common Subsequence
// Approach: dp[i][j] = LCS of prefixes; match -> diagonal + 1, else max(up, left). Backtrack for the string.
// Time: O(n * m)   Space: O(n * m)
public class Solution {
    // Returns {length, sequence} as {Integer, String}.
    static Object[] lcs(String a, String b) {
        int n = a.length(), m = b.length();
        int[][] dp = new int[n + 1][m + 1];                  // row/col 0 = empty prefix
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++)
                dp[i][j] = (a.charAt(i - 1) == b.charAt(j - 1))
                    ? dp[i - 1][j - 1] + 1 : Math.max(dp[i - 1][j], dp[i][j - 1]);

        StringBuilder seq = new StringBuilder();             // rebuild one LCS from (n, m)
        int i = n, j = m;
        while (i > 0 && j > 0) {
            if (a.charAt(i - 1) == b.charAt(j - 1)) { seq.append(a.charAt(i - 1)); i--; j--; }
            else if (dp[i - 1][j] >= dp[i][j - 1]) i--;      // move toward the larger neighbor
            else j--;
        }
        return new Object[] {dp[n][m], seq.reverse().toString()};
    }

    public static void main(String[] args) {
        Object[][] tests = {{"abcde", "ace", 3}, {"abc", "abc", 3}, {"abc", "def", 0}, {"aaaa", "aa", 2}};
        for (Object[] t : tests) {
            Object[] r = lcs((String) t[0], (String) t[1]);
            System.out.println(t[0] + " / " + t[1] + ": expected " + t[2] + " vs got " + r[0] + " (\"" + r[1] + "\")");
        }
    }
}
