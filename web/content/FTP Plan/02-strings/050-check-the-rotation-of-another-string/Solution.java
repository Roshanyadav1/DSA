// #50 Check the rotation of another string
// Approach: every rotation of s is a substring of s+s; check length then search goal in s+s.
// Time: O(n) with KMP (String.contains shown, O(n^2) worst case)   Space: O(n)
public class Solution {
    static boolean rotateString(String s, String goal) {
        if (s.length() != goal.length()) return false;   // must have equal length
        String doubled = s + s;                          // contains all n rotations as windows
        return doubled.contains(goal);
    }

    public static void main(String[] args) {
        Object[][] tests = {
            {"abcde", "cdeab", true}, {"abcde", "abced", false}, {"aaa", "aaa", true}, {"aa", "a", false}};
        for (Object[] t : tests)
            System.out.println(t[0] + " -> " + t[1] + ": expected " + t[2] + " vs got "
                + rotateString((String) t[0], (String) t[1]));
    }
}
