// #38 Max circular subarray sum
// Approach: answer = max(normal Kadane max, total - Kadane min). If everything is negative,
//           total - min describes an empty subarray, so return the Kadane max instead.
// Time: O(n)   Space: O(1)
public class Solution {
    static long maxCircularSubarraySum(int[] nums) {
        long total = 0;
        long curMax = 0, maxSum = Long.MIN_VALUE;   // Kadane for the maximum
        long curMin = 0, minSum = Long.MAX_VALUE;   // Kadane for the minimum
        for (int x : nums) {
            total += x;
            curMax = Math.max(x, curMax + x);
            maxSum = Math.max(maxSum, curMax);
            curMin = Math.min(x, curMin + x);
            minSum = Math.min(minSum, curMin);
        }
        if (maxSum < 0) return maxSum;              // all negative: wrapped case would be empty
        return Math.max(maxSum, total - minSum);    // wrapped = drop the worst middle block
    }

    public static void main(String[] args) {
        int[][] nums = {{5, -3, 5}, {-3, -2, -3}, {1, -2, 3, -2}, {8, -1, 3, 4}};
        long[] expected = {10, -2, 3, 15};
        for (int i = 0; i < nums.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + maxCircularSubarraySum(nums[i]));
    }
}
