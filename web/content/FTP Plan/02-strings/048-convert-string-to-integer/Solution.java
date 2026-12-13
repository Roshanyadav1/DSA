// #48 Convert string to integer (atoi)
// Approach: linear scan in phases (spaces -> sign -> digits) with a pre-multiply overflow check.
// Time: O(n)   Space: O(1)
public class Solution {
    static int myAtoi(String s) {
        int n = s.length(), i = 0;
        while (i < n && s.charAt(i) == ' ') i++;                  // 1) leading spaces only
        int sign = 1;
        if (i < n && (s.charAt(i) == '+' || s.charAt(i) == '-')) { // 2) at most one sign
            sign = (s.charAt(i) == '-') ? -1 : 1;
            i++;
        }
        int result = 0;
        while (i < n && s.charAt(i) >= '0' && s.charAt(i) <= '9') { // 3) digits until the first non-digit
            int d = s.charAt(i) - '0';
            // result*10 + d > MAX  <=>  result > (MAX - d) / 10  (checked BEFORE overflow)
            if (result > (Integer.MAX_VALUE - d) / 10) return sign == 1 ? Integer.MAX_VALUE : Integer.MIN_VALUE;
            result = result * 10 + d;
            i++;
        }
        return sign * result;
    }

    public static void main(String[] args) {
        Object[][] tests = {
            {"   -42", -42}, {"4193 with words", 4193}, {"words and 987", 0},
            {"-91283472332", Integer.MIN_VALUE}, {"2147483648", Integer.MAX_VALUE}, {"+-12", 0},
            {"0032", 32}, {"", 0}, {"-2147483648", Integer.MIN_VALUE}};
        for (Object[] t : tests)
            System.out.println("\"" + t[0] + "\": expected " + t[1] + " vs got " + myAtoi((String) t[0]));
    }
}
