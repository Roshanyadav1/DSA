// #209 Longest Common Subsequence
// Approach: dp[i][j] = LCS of a[0..i-1], b[0..j-1].
//   match -> dp[i-1][j-1] + 1, else max(dp[i-1][j], dp[i][j-1]); row/col 0 = 0.
//   Memoization + tabulation, plus reconstruction of one LCS string.
// Time: O(n * m)   Space: O(n * m)
import java.util.Arrays;

public class Solution {
    static int lcsMemo(int i, int j, String a, String b, int[][] memo) {
        if (i == 0 || j == 0) return 0;                          // an empty prefix
        if (memo[i][j] != -1) return memo[i][j];
        if (a.charAt(i - 1) == b.charAt(j - 1)) return memo[i][j] = 1 + lcsMemo(i - 1, j - 1, a, b, memo);
        return memo[i][j] = Math.max(lcsMemo(i - 1, j, a, b, memo), lcsMemo(i, j - 1, a, b, memo));
    }

    // Holds {length, one LCS string}
    record Result(int length, String lcs) {}

    static Result lcsTab(String a, String b) {
        int n = a.length(), m = b.length();
        int[][] dp = new int[n + 1][m + 1];
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++)
                dp[i][j] = (a.charAt(i - 1) == b.charAt(j - 1)) ? dp[i - 1][j - 1] + 1
                                                                : Math.max(dp[i - 1][j], dp[i][j - 1]);
        // Walk back: a diagonal move on a match contributes a character
        StringBuilder s = new StringBuilder();
        int i = n, j = m;
        while (i > 0 && j > 0) {
            if (a.charAt(i - 1) == b.charAt(j - 1)) { s.append(a.charAt(i - 1)); i--; j--; }
            else if (dp[i - 1][j] >= dp[i][j - 1]) i--;
            else j--;
        }
        return new Result(dp[n][m], s.reverse().toString());
    }

    record T(String a, String b, int expected) {}

    public static void main(String[] args) {
        T[] tests = {new T("abcde", "ace", 3), new T("abc", "def", 0), new T("abc", "abc", 3),
                     new T("AGGTAB", "GXTXAYB", 4)};
        for (T t : tests) {
            int[][] memo = new int[t.a().length() + 1][t.b().length() + 1];
            for (int[] row : memo) Arrays.fill(row, -1);
            Result r = lcsTab(t.a(), t.b());
            System.out.println(t.a() + " / " + t.b() + "  expected " + t.expected()
                    + " vs got memo=" + lcsMemo(t.a().length(), t.b().length(), t.a(), t.b(), memo)
                    + " tab=" + r.length() + " (\"" + r.lcs() + "\")");
        }
    }
}
