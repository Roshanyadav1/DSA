// #111 Factorial of a number
// Approach: n! = n * (n-1)!, base case 0! = 1! = 1. Iterative variant also shown.
// Time: O(n)   Space: O(n) recursion stack (O(1) iterative)
public class Solution {
    static long factorial(int n) {
        if (n <= 1) return 1;            // base case: 0! = 1! = 1
        return n * factorial(n - 1);     // shrink the problem by one
    }

    static long factorialIter(int n) {
        long res = 1;
        for (int i = 2; i <= n; i++) res *= i;
        return res;
    }

    public static void main(String[] args) {
        long[][] tests = {{5, 120}, {0, 1}, {1, 1}, {10, 3628800}, {20, 2432902008176640000L}};
        for (long[] t : tests) {
            int n = (int) t[0];
            long expected = t[1];
            System.out.println("n = " + n + ": expected " + expected + " vs got " + factorial(n)
                    + " (iterative " + factorialIter(n) + ")");
        }
    }
}
