// #67 Shortest Common Supersequence
// Approach: build the LCS table, then backtrack: shared chars written once, others from the side that
//           keeps the larger LCS; flush leftovers and reverse. Length = n + m - LCS.
// Time: O(n * m)   Space: O(n * m)
public class Solution {
    static String shortestCommonSupersequence(String a, String b) {
        int n = a.length(), m = b.length();
        int[][] dp = new int[n + 1][m + 1];
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++)
                dp[i][j] = (a.charAt(i - 1) == b.charAt(j - 1))
                    ? dp[i - 1][j - 1] + 1 : Math.max(dp[i - 1][j], dp[i][j - 1]);

        StringBuilder res = new StringBuilder();      // built backwards
        int i = n, j = m;
        while (i > 0 && j > 0) {
            if (a.charAt(i - 1) == b.charAt(j - 1)) { res.append(a.charAt(i - 1)); i--; j--; } // shared: once
            else if (dp[i - 1][j] >= dp[i][j - 1]) res.append(a.charAt(--i));  // a[i-1] not in LCS path
            else res.append(b.charAt(--j));
        }
        while (i > 0) res.append(a.charAt(--i));      // leftovers of either string
        while (j > 0) res.append(b.charAt(--j));
        return res.reverse().toString();
    }

    static boolean isSubsequence(String sub, String s) {
        int k = 0;
        for (int i = 0; i < s.length(); i++)
            if (k < sub.length() && sub.charAt(k) == s.charAt(i)) k++;
        return k == sub.length();
    }

    public static void main(String[] args) {
        // Several SCS may exist, so we print the expected example and also validate length + subsequence property.
        String[][] tests = {{"abac", "cab", "cabac"}, {"geek", "eke", "gekek"}, {"abc", "def", "defabc"}};
        for (String[] t : tests) {
            String got = shortestCommonSupersequence(t[0], t[1]);
            boolean valid = got.length() == t[2].length() && isSubsequence(t[0], got) && isSubsequence(t[1], got);
            System.out.println(t[0] + " + " + t[1] + ": expected \"" + t[2] + "\" vs got \"" + got + "\""
                + (valid ? "  [valid SCS]" : "  [INVALID]"));
        }
    }
}
