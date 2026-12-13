// #65 Wildcard Matching
// Approach: dp[i][j] = s[0..i) matches p[0..j). '*' -> dp[i][j-1] (empty) or dp[i-1][j] (eat one char);
//           '?' or equal char -> dp[i-1][j-1].
// Time: O(n * m)   Space: O(n * m)
public class Solution {
    static boolean isMatch(String s, String p) {
        int n = s.length(), m = p.length();
        boolean[][] dp = new boolean[n + 1][m + 1];
        dp[0][0] = true;
        for (int j = 1; j <= m; j++) dp[0][j] = dp[0][j - 1] && p.charAt(j - 1) == '*';   // only leading stars match ""
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                char pc = p.charAt(j - 1);
                if (pc == '*')
                    dp[i][j] = dp[i][j - 1] || dp[i - 1][j];   // star matches empty OR absorbs s[i-1]
                else if (pc == '?' || pc == s.charAt(i - 1))
                    dp[i][j] = dp[i - 1][j - 1];
            }
        }
        return dp[n][m];
    }

    public static void main(String[] args) {
        Object[][] tests = {
            {"aa", "a", false}, {"aa", "*", true}, {"cb", "?a", false}, {"adceb", "*a*b", true}, {"acdcb", "a*c?b", false}, {"", "***", true}};
        for (Object[] t : tests)
            System.out.println("s=\"" + t[0] + "\", p=\"" + t[1] + "\": expected " + t[2] + " vs got "
                + isMatch((String) t[0], (String) t[1]));
    }
}
