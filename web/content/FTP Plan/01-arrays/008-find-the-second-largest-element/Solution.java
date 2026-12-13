// #8 Find the second largest element
// Approach: one pass tracking the top two DISTINCT values (first > second).
// Time: O(n)   Space: O(1)
public class Solution {
    static int secondLargest(int[] arr) {
        long first = Long.MIN_VALUE, second = Long.MIN_VALUE;   // sentinels below any int value
        for (int x : arr) {
            if (x > first) {
                second = first;               // old max is pushed down to second place
                first = x;
            } else if (x > second && x != first) {   // x != first keeps the answer distinct
                second = x;
            }
        }
        return second == Long.MIN_VALUE ? -1 : (int) second;
    }

    public static void main(String[] args) {
        int[][] arrs = {{12, 35, 1, 10, 34, 1}, {10, 10, 10}, {5, 5, 3}, {-7, -3, -9}};
        int[] expected = {34, -1, 3, -7};
        for (int i = 0; i < arrs.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + secondLargest(arrs[i]));
    }
}
