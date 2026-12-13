// #33 Smallest subarray with sum greater than X
// Approach: variable sliding window (non-negative values): expand right, shrink left while sum > x.
// Time: O(n)   Space: O(1)
public class Solution {
    static int smallestSubWithSum(int[] arr, long x) {
        int n = arr.length, best = Integer.MAX_VALUE, left = 0;
        long sum = 0;
        for (int right = 0; right < n; right++) {
            sum += arr[right];
            while (sum > x) {                     // window is valid: record, then try to shrink
                best = Math.min(best, right - left + 1);
                sum -= arr[left++];
            }
        }
        return best == Integer.MAX_VALUE ? 0 : best;   // 0 means no such subarray
    }

    public static void main(String[] args) {
        int[][] arrs = {{1, 4, 45, 6, 0, 19}, {1, 10, 5, 2, 7}, {1, 2, 3}};
        long[] xs = {51, 9, 100};
        int[] expected = {3, 1, 0};
        for (int i = 0; i < arrs.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + smallestSubWithSum(arrs[i], xs[i]));
    }
}
