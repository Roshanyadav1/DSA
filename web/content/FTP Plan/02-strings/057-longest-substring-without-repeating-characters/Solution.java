// #57 Longest substring without repeating characters
// Approach: sliding window; jump `left` past the previous occurrence of s[right] using a last-seen table.
// Time: O(n)   Space: O(1) (fixed-size table)
import java.util.Arrays;

public class Solution {
    static int lengthOfLongestSubstring(String s) {
        int[] lastSeen = new int[65536];          // indexed directly by the 16-bit char
        Arrays.fill(lastSeen, -1);
        int left = 0, best = 0;
        for (int right = 0; right < s.length(); right++) {
            char c = s.charAt(right);
            if (lastSeen[c] >= left) left = lastSeen[c] + 1;   // only a repeat INSIDE the window matters
            lastSeen[c] = right;
            best = Math.max(best, right - left + 1);
        }
        return best;
    }

    public static void main(String[] args) {
        Object[][] tests = {{"abcabcbb", 3}, {"bbbbb", 1}, {"pwwkew", 3}, {"", 0}, {"abba", 2}};
        for (Object[] t : tests)
            System.out.println("\"" + t[0] + "\": expected " + t[1] + " vs got "
                + lengthOfLongestSubstring((String) t[0]));
    }
}
