// #55 Minimum window substring
// Approach: sliding window with need[] counts and a `missing` counter; expand r, shrink l while valid.
// Time: O(|s| + |t|)   Space: O(1) (128-entry table)
public class Solution {
    static String minWindow(String s, String t) {
        if (t.length() > s.length()) return "";
        int[] need = new int[128];
        for (int i = 0; i < t.length(); i++) need[t.charAt(i)]++;
        int missing = t.length();                 // chars of t not yet covered by the window
        int l = 0, bestStart = 0, bestLen = Integer.MAX_VALUE;
        for (int r = 0; r < s.length(); r++) {
            if (need[s.charAt(r)] > 0) missing--;     // this char was still required
            need[s.charAt(r)]--;                      // negative => surplus in the window
            while (missing == 0) {                    // window covers t: try to shrink
                if (r - l + 1 < bestLen) { bestLen = r - l + 1; bestStart = l; }
                need[s.charAt(l)]++;
                if (need[s.charAt(l)] > 0) missing++; // removed a required char
                l++;
            }
        }
        return bestLen == Integer.MAX_VALUE ? "" : s.substring(bestStart, bestStart + bestLen);
    }

    public static void main(String[] args) {
        String[][] tests = {
            {"ADOBECODEBANC", "ABC", "BANC"}, {"a", "a", "a"}, {"a", "aa", ""}, {"aaflslflsldkalskaaa", "aaa", "aaa"}};
        for (String[] t : tests)
            System.out.println("s=\"" + t[0] + "\", t=\"" + t[1] + "\": expected \"" + t[2]
                + "\" vs got \"" + minWindow(t[0], t[1]) + "\"");
    }
}
