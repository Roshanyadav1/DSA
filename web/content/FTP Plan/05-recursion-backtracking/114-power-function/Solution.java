// #114 Power function (x^n)
// Approach: fast exponentiation. x^N = (x^(N/2))^2, times x if N is odd. Negative n -> use 1/x.
// Time: O(log n)   Space: O(log n) recursion stack
import java.util.Locale;

public class Solution {
    static double fastPow(double x, long n) {
        if (n == 0) return 1.0;
        double half = fastPow(x, n / 2);        // compute the half power only ONCE
        return (n % 2 == 0) ? half * half : half * half * x;
    }

    static double myPow(double x, int n) {
        long N = n;                             // widen first: -MIN_VALUE overflows int
        if (N < 0) {
            x = 1 / x;
            N = -N;
        }
        return fastPow(x, N);
    }

    public static void main(String[] args) {
        double[] xs = {2.0, 2.0, 2.1, 5.0, 1.0};
        int[] ns = {10, -2, 3, 0, Integer.MIN_VALUE};
        double[] expected = {1024.0, 0.25, 9.261, 1.0, 1.0};
        for (int i = 0; i < xs.length; i++)
            System.out.println(String.format(Locale.ROOT, "%.5f^%d: expected %.5f vs got %.5f",
                    xs[i], ns[i], expected[i], myPow(xs[i], ns[i])));
    }
}
