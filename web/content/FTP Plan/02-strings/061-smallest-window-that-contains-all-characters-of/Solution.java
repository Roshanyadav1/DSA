// #61 Smallest window that contains all characters of another string
// Approach: sliding window with need[26] and a `required` counter; expand r, shrink l while valid.
//           Strict '<' keeps the leftmost window among equal lengths. Returns "-1" if none (GFG).
// Time: O(|s| + |p|)   Space: O(1) (26 counters)
public class Solution {
    static String smallestWindow(String s, String p) {
        if (p.length() > s.length()) return "-1";
        int[] need = new int[26];
        for (int i = 0; i < p.length(); i++) need[p.charAt(i) - 'a']++;
        int required = p.length();                // characters of p still uncovered
        int l = 0, bestStart = -1, bestLen = Integer.MAX_VALUE;
        for (int r = 0; r < s.length(); r++) {
            if (need[s.charAt(r) - 'a']-- > 0) required--;     // covered one required copy
            while (required == 0) {
                if (r - l + 1 < bestLen) { bestLen = r - l + 1; bestStart = l; }
                if (++need[s.charAt(l) - 'a'] > 0) required++; // dropped a needed copy -> window breaks
                l++;
            }
        }
        return bestStart == -1 ? "-1" : s.substring(bestStart, bestStart + bestLen);
    }

    public static void main(String[] args) {
        String[][] tests = {
            {"timetopractice", "toc", "toprac"}, {"zoomlazapzo", "oza", "apzo"}, {"zoom", "zooe", "-1"}, {"abab", "ab", "ab"}};
        for (String[] t : tests)
            System.out.println("s=\"" + t[0] + "\", p=\"" + t[1] + "\": expected \"" + t[2]
                + "\" vs got \"" + smallestWindow(t[0], t[1]) + "\"");
    }
}
