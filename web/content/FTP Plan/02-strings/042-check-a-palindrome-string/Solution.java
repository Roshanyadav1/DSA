// #42 Check a palindrome string
// Approach: two pointers moving inward, skipping non-alphanumerics, comparing lowercase.
// Time: O(n)   Space: O(1)
public class Solution {
    static boolean isPalindrome(String s) {
        int l = 0, r = s.length() - 1;
        while (l < r) {
            while (l < r && !Character.isLetterOrDigit(s.charAt(l))) l++;   // skip junk on the left
            while (l < r && !Character.isLetterOrDigit(s.charAt(r))) r--;   // skip junk on the right
            if (Character.toLowerCase(s.charAt(l)) != Character.toLowerCase(s.charAt(r))) return false;
            l++;
            r--;
        }
        return true;
    }

    public static void main(String[] args) {
        Object[][] tests = {
            {"A man, a plan, a canal: Panama", true}, {"race a car", false}, {" ", true}, {"0P", false}};
        for (Object[] t : tests) {
            String s = (String) t[0];
            System.out.println("\"" + s + "\": expected " + t[1] + " vs got " + isPalindrome(s));
        }
    }
}
