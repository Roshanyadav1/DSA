// #25 Maximum product subarray
// Approach: Kadane variant tracking both max and min product ending at i (a negative swaps them).
// Time    : O(n)
// Space   : O(1)
public class Solution {
    static long maxProduct(int[] nums) {
        long curMax = nums[0], curMin = nums[0], best = nums[0];
        for (int i = 1; i < nums.length; i++) {
            long x = nums[i];
            if (x < 0) {                       // negative: smallest becomes largest
                long t = curMax;
                curMax = curMin;
                curMin = t;
            }
            curMax = Math.max(x, curMax * x);  // extend or restart at x
            curMin = Math.min(x, curMin * x);
            best = Math.max(best, curMax);
        }
        return best;
    }

    public static void main(String[] args) {
        int[][] nums = {{2, 3, -2, 4}, {-2, 3, -4}, {-2, 0, -1}, {-3}};
        long[] expected = {6, 24, 0, -3};
        for (int i = 0; i < nums.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + maxProduct(nums[i]));
    }
}
