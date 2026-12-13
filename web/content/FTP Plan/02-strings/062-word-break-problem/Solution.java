// #62 Word Break problem
// Approach: dp[i] = prefix s[0..i) can be segmented; dp[i] |= dp[j] && s[j..i) in dict, j within maxLen.
// Time: O(n * L^2) with L = longest word   Space: O(n + dict size)
import java.util.HashSet;
import java.util.List;
import java.util.Set;

public class Solution {
    static boolean wordBreak(String s, List<String> wordDict) {
        Set<String> dict = new HashSet<>(wordDict);
        int maxLen = 0;
        for (String w : wordDict) maxLen = Math.max(maxLen, w.length());
        int n = s.length();
        boolean[] dp = new boolean[n + 1];
        dp[0] = true;                                         // empty prefix is always breakable
        for (int i = 1; i <= n; i++) {
            for (int j = i - 1; j >= Math.max(0, i - maxLen); j--) {   // last word is s[j..i), at most maxLen long
                if (dp[j] && dict.contains(s.substring(j, i))) {
                    dp[i] = true;
                    break;
                }
            }
        }
        return dp[n];
    }

    public static void main(String[] args) {
        String[] ss = {"leetcode", "applepenapple", "catsandog", "aaaa"};
        List<List<String>> dicts = List.of(
            List.of("leet", "code"), List.of("apple", "pen"),
            List.of("cats", "dog", "sand", "and", "cat"), List.of("a"));
        boolean[] expected = {true, true, false, true};
        for (int i = 0; i < ss.length; i++)
            System.out.println("\"" + ss[i] + "\": expected " + expected[i] + " vs got " + wordBreak(ss[i], dicts.get(i)));
    }
}
