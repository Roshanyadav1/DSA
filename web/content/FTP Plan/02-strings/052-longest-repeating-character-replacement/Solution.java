// #52 Longest Repeating Character Replacement
// Approach: sliding window; valid iff windowLen - maxFreq <= k. Grow right, slide left by one when invalid.
// Time: O(n)   Space: O(1) (26 counters)
public class Solution {
    static int characterReplacement(String s, int k) {
        int[] cnt = new int[26];
        int l = 0, maxFreq = 0, best = 0;
        for (int r = 0; r < s.length(); r++) {
            maxFreq = Math.max(maxFreq, ++cnt[s.charAt(r) - 'A']);
            // too many letters to change: slide the window (it never shrinks below the best size)
            if ((r - l + 1) - maxFreq > k) {
                cnt[s.charAt(l) - 'A']--;
                l++;
            }
            // maxFreq may be stale (too high) after sliding; that only stops growth, never inflates best
            best = Math.max(best, r - l + 1);
        }
        return best;
    }

    public static void main(String[] args) {
        Object[][] tests = {{"ABAB", 2, 4}, {"AABABBA", 1, 4}, {"AAAA", 0, 4}, {"ABCDE", 0, 1}};
        for (Object[] t : tests)
            System.out.println("\"" + t[0] + "\", k=" + t[1] + ": expected " + t[2] + " vs got "
                + characterReplacement((String) t[0], (Integer) t[1]));
    }
}
