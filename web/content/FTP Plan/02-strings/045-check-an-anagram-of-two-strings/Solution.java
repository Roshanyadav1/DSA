// #45 Check an anagram of two strings
// Approach: 26-slot frequency array: +1 for chars of s, -1 for chars of t; all must end at 0.
// Time: O(n)   Space: O(1) (fixed alphabet)
public class Solution {
    static boolean isAnagram(String s, String t) {
        if (s.length() != t.length()) return false;   // different lengths can't match
        int[] cnt = new int[26];
        for (int i = 0; i < s.length(); i++) {
            cnt[s.charAt(i) - 'a']++;
            cnt[t.charAt(i) - 'a']--;
        }
        for (int c : cnt)
            if (c != 0) return false;                 // some letter is unbalanced
        return true;
    }

    public static void main(String[] args) {
        Object[][] tests = {
            {"anagram", "nagaram", true}, {"rat", "car", false}, {"a", "ab", false}, {"aacc", "ccac", false}};
        for (Object[] t : tests)
            System.out.println(t[0] + " / " + t[1] + ": expected " + t[2] + " vs got "
                + isAnagram((String) t[0], (String) t[1]));
    }
}
