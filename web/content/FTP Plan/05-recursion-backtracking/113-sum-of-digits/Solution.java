// #113 Sum of digits
// Approach: sum(n) = n%10 + sum(n/10), base case sum(0) = 0.
// Time: O(log10 n)   Space: O(log10 n) recursion stack
public class Solution {
    static int digitSum(long n) {
        if (n == 0) return 0;                       // no digits left
        return (int) (n % 10) + digitSum(n / 10);   // last digit + sum of the rest
    }

    public static void main(String[] args) {
        long[][] tests = {{12345, 15}, {9005, 14}, {0, 0}, {7, 7}, {999999999999999999L, 162}};
        for (long[] t : tests)
            System.out.println("n = " + t[0] + ": expected " + t[1] + " vs got " + digitSum(t[0]));
    }
}
