// #41 Reverse a string
// Approach: two pointers from both ends, swap and move inward.
// Time: O(n)   Space: O(1) extra (Java needs a char[] copy since String is immutable)
public class Solution {
    static String reverseString(String str) {
        char[] s = str.toCharArray();           // Java strings are immutable -> work on a char array
        int l = 0, r = s.length - 1;
        while (l < r) {
            char t = s[l];
            s[l] = s[r];
            s[r] = t;
            l++;
            r--;
        }
        return new String(s);
    }

    public static void main(String[] args) {
        String[][] tests = {{"hello", "olleh"}, {"Hannah", "hannaH"}, {"", ""}, {"a", "a"}};
        for (String[] t : tests) {
            String got = reverseString(t[0]);
            System.out.println("\"" + t[0] + "\": expected \"" + t[1] + "\" vs got \"" + got + "\"");
        }
    }
}
