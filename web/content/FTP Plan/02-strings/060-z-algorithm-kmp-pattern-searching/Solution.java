// #60 Z-Algorithm / KMP Pattern Searching
// Approach: KMP with the lps (longest proper prefix = suffix) array; Z-algorithm shown as a cross-check.
// Time: O(n + m)   Space: O(m) for KMP, O(n + m) for Z
import java.util.ArrayList;
import java.util.List;

public class Solution {
    static int[] buildLps(String pat) {
        int m = pat.length();
        int[] lps = new int[m];
        int len = 0;                                 // length of current matched prefix
        for (int i = 1; i < m; i++) {
            while (len > 0 && pat.charAt(i) != pat.charAt(len)) len = lps[len - 1];   // shorter border
            if (pat.charAt(i) == pat.charAt(len)) len++;
            lps[i] = len;
        }
        return lps;
    }

    static List<Integer> kmpSearch(String txt, String pat) {
        List<Integer> res = new ArrayList<>();
        int n = txt.length(), m = pat.length();
        if (m == 0 || m > n) return res;
        int[] lps = buildLps(pat);
        int j = 0;                                   // chars of pat matched so far
        for (int i = 0; i < n; i++) {                // i never moves backwards
            while (j > 0 && txt.charAt(i) != pat.charAt(j)) j = lps[j - 1];
            if (txt.charAt(i) == pat.charAt(j)) j++;
            if (j == m) {
                res.add(i - m + 1);
                j = lps[j - 1];                      // keep going to find overlapping matches
            }
        }
        return res;
    }

    static List<Integer> zSearch(String txt, String pat) {
        List<Integer> res = new ArrayList<>();
        int m = pat.length();
        if (m == 0 || m > txt.length()) return res;
        String s = pat + '$' + txt;                  // '$' must not occur in pat or txt
        int n = s.length();
        int[] z = new int[n];
        for (int i = 1, l = 0, r = 0; i < n; i++) {
            if (i < r) z[i] = Math.min(r - i, z[i - l]);   // reuse info from the [l, r) window
            while (i + z[i] < n && s.charAt(z[i]) == s.charAt(i + z[i])) z[i]++;
            if (i + z[i] > r) { l = i; r = i + z[i]; }
            if (z[i] == m) res.add(i - m - 1);       // position in txt
        }
        return res;
    }

    public static void main(String[] args) {
        String[][] tests = {{"ababcabcabababd", "ababd"}, {"aaaaa", "aa"}, {"abc", "d"}};
        List<List<Integer>> expected = List.of(List.of(10), List.of(0, 1, 2, 3), List.of());
        for (int i = 0; i < tests.length; i++)
            System.out.println(tests[i][0] + " / " + tests[i][1] + ": expected " + expected.get(i)
                + " vs got KMP " + kmpSearch(tests[i][0], tests[i][1])
                + ", Z " + zSearch(tests[i][0], tests[i][1]));
    }
}
