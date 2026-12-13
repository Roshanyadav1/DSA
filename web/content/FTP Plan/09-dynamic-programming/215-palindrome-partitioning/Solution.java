// #215 Palindrome Partitioning (minimum cuts)
// Approach: pal[j][i] palindrome table, then cuts[i] = min cuts for s[0..i]:
//   0 if pal[0][i], else min over j>=1 with pal[j][i] of cuts[j-1] + 1.
//   Memoized front-partition recursion + tabulation.
// Time: O(n^2)   Space: O(n^2)
import java.util.Arrays;

public class Solution {
    static boolean[][] buildPal(String s) {
        int n = s.length();
        boolean[][] pal = new boolean[n][n];
        for (int j = n - 1; j >= 0; j--)                          // j descending so pal[j+1][*] is ready
            for (int i = j; i < n; i++)
                pal[j][i] = s.charAt(j) == s.charAt(i) && (i - j < 2 || pal[j + 1][i - 1]);
        return pal;
    }

    // f(i) = min number of palindromic pieces for suffix s[i..]
    static int piecesMemo(int i, String s, boolean[][] pal, int[] memo) {
        if (i == s.length()) return 0;
        if (memo[i] != -1) return memo[i];
        int best = Integer.MAX_VALUE;
        for (int j = i; j < s.length(); j++)
            if (pal[i][j]) best = Math.min(best, 1 + piecesMemo(j + 1, s, pal, memo)); // first piece s[i..j]
        return memo[i] = best;
    }

    static int minCutTab(String s) {
        int n = s.length();
        boolean[][] pal = buildPal(s);
        int[] cuts = new int[n];
        for (int i = 0; i < n; i++) {
            if (pal[0][i]) { cuts[i] = 0; continue; }             // whole prefix is a palindrome
            cuts[i] = i;                                          // worst case: cut between every char
            for (int j = 1; j <= i; j++)
                if (pal[j][i]) cuts[i] = Math.min(cuts[i], cuts[j - 1] + 1); // last piece s[j..i]
        }
        return cuts[n - 1];
    }

    record T(String s, int expected) {}

    public static void main(String[] args) {
        T[] tests = {new T("aab", 1), new T("ababbbabbababa", 3), new T("a", 0), new T("abc", 2),
                     new T("racecar", 0)};
        for (T t : tests) {
            boolean[][] pal = buildPal(t.s());
            int[] memo = new int[t.s().length()];
            Arrays.fill(memo, -1);
            System.out.println(t.s() + "  expected " + t.expected() + " vs got memo="
                    + (piecesMemo(0, t.s(), pal, memo) - 1) + " tab=" + minCutTab(t.s()));
        }
    }
}
