// #10 Find missing number in 1 to n
// Approach: expected sum n(n+1)/2 minus the actual sum (long). XOR variant shown too.
// Time: O(n)   Space: O(1)
public class Solution {
    static int missingNumber(int n, int[] arr) {
        long expected = 1L * n * (n + 1) / 2;   // 1L forces 64-bit math before multiplying
        long actual = 0;
        for (int x : arr) actual += x;
        return (int) (expected - actual);
    }

    // Overflow-free alternative: pairs cancel under XOR, only the missing value survives.
    static int missingNumberXor(int n, int[] arr) {
        int x = 0;
        for (int i = 1; i <= n; i++) x ^= i;
        for (int v : arr) x ^= v;
        return x;
    }

    public static void main(String[] args) {
        int[] ns = {5, 2, 3};
        int[][] arrs = {{1, 2, 4, 5}, {1}, {2, 3}};
        int[] expected = {3, 2, 1};
        for (int i = 0; i < ns.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + missingNumber(ns[i], arrs[i])
                + " (xor: " + missingNumberXor(ns[i], arrs[i]) + ")");
    }
}
