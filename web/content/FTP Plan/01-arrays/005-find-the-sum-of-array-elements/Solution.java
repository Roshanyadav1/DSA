// #5 Find the sum of array elements
// Approach: one pass with a long accumulator (avoids 32-bit overflow).
// Time: O(n)   Space: O(1)
public class Solution {
    static long arraySum(int[] arr) {
        long sum = 0;                         // 64-bit: 3 * 1e9 would overflow an int
        for (int x : arr) sum += x;
        return sum;
    }

    public static void main(String[] args) {
        int[][] arrs = {{3, 1, 4, 1, 5}, {1000000000, 1000000000, 1000000000}, {}, {-4, 2, -1}};
        long[] expected = {14, 3000000000L, 0, -3};
        for (int i = 0; i < arrs.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + arraySum(arrs[i]));
    }
}
