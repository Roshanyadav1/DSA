// #9 Count even and odd numbers
// Approach: one pass, check the lowest bit (x & 1); odd = n - even.
// Time: O(n)   Space: O(1)
public class Solution {
    static int[] countEvenOdd(int[] arr) {
        int even = 0;
        for (int x : arr)
            if ((x & 1) == 0) even++;         // & 1 is safe for negatives; x % 2 == 1 is not
        return new int[]{even, arr.length - even};
    }

    public static void main(String[] args) {
        int[][] arrs = {{2, 3, 4, 5, 6}, {-3, -2, 0, 7}, {}};
        int[][] expected = {{3, 2}, {2, 2}, {0, 0}};
        for (int i = 0; i < arrs.length; i++) {
            int[] r = countEvenOdd(arrs[i]);
            System.out.println("expected even=" + expected[i][0] + " odd=" + expected[i][1]
                + " vs got even=" + r[0] + " odd=" + r[1]);
        }
    }
}
