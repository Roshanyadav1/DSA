// #212 Edit Distance
// Approach: dp[i][j] = min edits a[0..i-1] -> b[0..j-1].
//   equal -> dp[i-1][j-1]; else 1 + min(replace dp[i-1][j-1], delete dp[i-1][j], insert dp[i][j-1]).
//   dp[i][0] = i, dp[0][j] = j. Memoization + tabulation.
// Time: O(n * m)   Space: O(n * m)
import java.util.Arrays;

public class Solution {
    static int editMemo(int i, int j, String a, String b, int[][] memo) {
        if (i == 0) return j;                                     // insert remaining j chars
        if (j == 0) return i;                                     // delete remaining i chars
        if (memo[i][j] != -1) return memo[i][j];
        if (a.charAt(i - 1) == b.charAt(j - 1)) return memo[i][j] = editMemo(i - 1, j - 1, a, b, memo);
        return memo[i][j] = 1 + Math.min(editMemo(i - 1, j - 1, a, b, memo),        // replace
                Math.min(editMemo(i - 1, j, a, b, memo),                            // delete
                         editMemo(i, j - 1, a, b, memo)));                          // insert
    }

    static int editTab(String a, String b) {
        int n = a.length(), m = b.length();
        int[][] dp = new int[n + 1][m + 1];
        for (int i = 0; i <= n; i++) dp[i][0] = i;
        for (int j = 0; j <= m; j++) dp[0][j] = j;
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++)
                dp[i][j] = (a.charAt(i - 1) == b.charAt(j - 1))
                        ? dp[i - 1][j - 1]
                        : 1 + Math.min(dp[i - 1][j - 1], Math.min(dp[i - 1][j], dp[i][j - 1]));
        return dp[n][m];
    }

    record T(String a, String b, int expected) {}

    public static void main(String[] args) {
        T[] tests = {new T("horse", "ros", 3), new T("intention", "execution", 5),
                     new T("", "abc", 3), new T("same", "same", 0)};
        for (T t : tests) {
            int[][] memo = new int[t.a().length() + 1][t.b().length() + 1];
            for (int[] row : memo) Arrays.fill(row, -1);
            System.out.println("\"" + t.a() + "\" -> \"" + t.b() + "\"  expected " + t.expected()
                    + " vs got memo=" + editMemo(t.a().length(), t.b().length(), t.a(), t.b(), memo)
                    + " tab=" + editTab(t.a(), t.b()));
        }
    }
}
