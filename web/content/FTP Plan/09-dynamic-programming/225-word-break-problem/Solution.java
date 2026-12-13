// #225 Word Break Problem (DP)
// Approach: dp[i] = prefix s[0..i) is segmentable; dp[0] = true;
//   dp[i] = OR over j of dp[j] && s[j..i) in dict (length capped at the longest word).
//   Memoization (suffix form) + tabulation.
// Time: O(n * L * L) with cap L = longest word   Space: O(n + dict)
import java.util.Arrays;
import java.util.HashSet;
import java.util.Set;

public class Solution {
    // f(start): can s[start..] be segmented? memo: -1 unknown, 0 no, 1 yes
    static boolean breakMemo(int start, String s, Set<String> dict, int maxLen, int[] memo) {
        if (start == s.length()) return true;
        if (memo[start] != -1) return memo[start] == 1;
        for (int len = 1; len <= maxLen && start + len <= s.length(); len++)
            if (dict.contains(s.substring(start, start + len)) && breakMemo(start + len, s, dict, maxLen, memo)) {
                memo[start] = 1;                                  // first word s[start..start+len)
                return true;
            }
        memo[start] = 0;
        return false;
    }

    static boolean breakTab(String s, Set<String> dict, int maxLen) {
        int n = s.length();
        boolean[] dp = new boolean[n + 1];
        dp[0] = true;                                             // empty prefix
        for (int i = 1; i <= n; i++)
            for (int j = i - 1; j >= Math.max(0, i - maxLen); j--) // last word s[j..i)
                if (dp[j] && dict.contains(s.substring(j, i))) { dp[i] = true; break; }
        return dp[n];
    }

    record T(String s, String[] words, boolean expected) {}

    public static void main(String[] args) {
        T[] tests = {
            new T("leetcode", new String[]{"leet", "code"}, true),
            new T("catsandog", new String[]{"cats", "dog", "sand", "and", "cat"}, false),
            new T("applepenapple", new String[]{"apple", "pen"}, true),
            new T("aaaaaaab", new String[]{"a", "aa", "aaa"}, false),
        };
        for (T t : tests) {
            Set<String> dict = new HashSet<>(Arrays.asList(t.words()));
            int maxLen = 0;
            for (String w : t.words()) maxLen = Math.max(maxLen, w.length());
            int[] memo = new int[t.s().length()];
            Arrays.fill(memo, -1);
            System.out.println(t.s() + "  expected " + t.expected() + " vs got memo="
                    + breakMemo(0, t.s(), dict, maxLen, memo) + " tab=" + breakTab(t.s(), dict, maxLen));
        }
    }
}
