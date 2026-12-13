// #51 Longest Palindromic Substring
// Approach: expand around each of the 2n-1 centers (odd: i,i  even: i,i+1); keep the widest.
// Time: O(n^2)   Space: O(1)
public class Solution {
    static int bestStart, bestLen;   // shared by expand(), mirrors the C++ lambda captures

    static void expand(String s, int l, int r) {
        int n = s.length();
        while (l >= 0 && r < n && s.charAt(l) == s.charAt(r)) { l--; r++; }
        int len = r - l - 1;                  // loop overshot by one on each side
        if (len > bestLen) { bestLen = len; bestStart = l + 1; }
    }

    static String longestPalindrome(String s) {
        int n = s.length();
        bestStart = 0;
        bestLen = n > 0 ? 1 : 0;
        for (int i = 0; i < n; i++) {
            expand(s, i, i);       // odd-length palindromes centered at i
            expand(s, i, i + 1);   // even-length palindromes centered between i and i+1
        }
        return s.substring(bestStart, bestStart + bestLen);
    }

    public static void main(String[] args) {
        String[][] tests = {{"babad", "bab"}, {"cbbd", "bb"}, {"a", "a"}, {"aaaa", "aaaa"}, {"forgeeksskeegfor", "geeksskeeg"}};
        for (String[] t : tests)
            System.out.println("\"" + t[0] + "\": expected \"" + t[1] + "\" vs got \"" + longestPalindrome(t[0]) + "\"");
    }
}
