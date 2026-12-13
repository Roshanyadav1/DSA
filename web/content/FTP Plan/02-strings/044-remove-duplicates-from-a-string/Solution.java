// #44 Remove duplicates from a string
// Approach: seen[] table + write pointer; keep first occurrence, preserve order, in place.
// Time: O(n)   Space: O(1) (fixed-size table, independent of n)
public class Solution {
    static String removeDuplicates(String str) {
        char[] s = str.toCharArray();
        boolean[] seen = new boolean[65536];      // Java char is 16-bit; a char indexes directly
        int write = 0;
        for (int i = 0; i < s.length; i++) {
            char c = s[i];
            if (!seen[c]) {
                seen[c] = true;
                s[write++] = c;                    // compact kept chars to the front (write <= i)
            }
        }
        return new String(s, 0, write);
    }

    public static void main(String[] args) {
        String[][] tests = {
            {"geeksforgeeks", "geksfor"}, {"programming", "progamin"}, {"abcab", "abc"}, {"aaaa", "a"}, {"", ""}};
        for (String[] t : tests)
            System.out.println("\"" + t[0] + "\": expected \"" + t[1] + "\" vs got \"" + removeDuplicates(t[0]) + "\"");
    }
}
