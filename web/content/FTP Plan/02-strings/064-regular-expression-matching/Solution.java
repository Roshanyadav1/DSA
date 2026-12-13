// #64 Regular Expression Matching
// Approach: dp[i][j] = s[0..i) matches p[0..j). For "x*": zero copies (dp[i][j-2]) or one more
//           copy if s[i-1] matches x (dp[i-1][j]). Otherwise a single-char match.
// Time: O(n * m)   Space: O(n * m)
public class Solution {
    static boolean match(char c, char x) { return x == '.' || x == c; }

    static boolean isMatch(String s, String p) {
        int n = s.length(), m = p.length();
        boolean[][] dp = new boolean[n + 1][m + 1];
        dp[0][0] = true;
        for (int j = 2; j <= m; j++)                        // empty s matches patterns like a*b*
            if (p.charAt(j - 1) == '*') dp[0][j] = dp[0][j - 2];
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (p.charAt(j - 1) == '*') {
                    // j >= 2 is guaranteed: every '*' has a preceding character
                    dp[i][j] = dp[i][j - 2]                                            // "x*" zero times
                        || (match(s.charAt(i - 1), p.charAt(j - 2)) && dp[i - 1][j]);  // consume one more s char
                } else {
                    dp[i][j] = match(s.charAt(i - 1), p.charAt(j - 1)) && dp[i - 1][j - 1];
                }
            }
        }
        return dp[n][m];
    }

    public static void main(String[] args) {
        Object[][] tests = {
            {"aa", "a", false}, {"aa", "a*", true}, {"ab", ".*", true}, {"aab", "c*a*b", true}, {"mississippi", "mis*is*p*.", false}};
        for (Object[] t : tests)
            System.out.println("s=\"" + t[0] + "\", p=\"" + t[1] + "\": expected " + t[2] + " vs got "
                + isMatch((String) t[0], (String) t[1]));
    }
}
