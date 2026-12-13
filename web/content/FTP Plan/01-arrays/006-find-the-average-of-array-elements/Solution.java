// #6 Find the average of array elements
// Approach: sum in long, then cast to double BEFORE dividing (avoid integer division).
// Time: O(n)   Space: O(1)
public class Solution {
    static double average(int[] arr) {
        if (arr.length == 0) return 0.0;      // define the empty case instead of dividing by zero
        long sum = 0;
        for (int x : arr) sum += x;
        return (double) sum / arr.length;     // cast first: 10 / 4 would be 2 in integer math
    }

    public static void main(String[] args) {
        int[][] arrs = {{1, 2, 3, 4}, {10, 20, 30}, {-1, 2}};
        double[] expected = {2.5, 20.0, 0.5};
        for (int i = 0; i < arrs.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + average(arrs[i]));
    }
}
