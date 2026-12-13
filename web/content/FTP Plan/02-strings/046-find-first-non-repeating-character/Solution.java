// #46 Find first non-repeating character
// Approach: pass 1 counts each letter; pass 2 scans s in order and returns first index with count 1.
// Time: O(n)   Space: O(1) (26 counters)
public class Solution {
    static int firstUniqChar(String s) {
        int[] freq = new int[26];
        for (int i = 0; i < s.length(); i++) freq[s.charAt(i) - 'a']++;
        for (int i = 0; i < s.length(); i++)          // scan the STRING, not the table, to respect order
            if (freq[s.charAt(i) - 'a'] == 1) return i;
        return -1;
    }

    public static void main(String[] args) {
        Object[][] tests = {{"leetcode", 0}, {"loveleetcode", 2}, {"aabb", -1}, {"aabbc", 4}};
        for (Object[] t : tests)
            System.out.println("\"" + t[0] + "\": expected " + t[1] + " vs got " + firstUniqChar((String) t[0]));
    }
}
