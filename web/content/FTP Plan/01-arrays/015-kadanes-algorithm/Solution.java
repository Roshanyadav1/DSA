// #15 Kadane's Algorithm (max subarray sum)
// Approach: at each index either extend the running subarray or restart at the current element.
// Time: O(n)   Space: O(1)
public class Solution {
    static long maxSubArray(int[] nums) {
        long cur = nums[0], best = nums[0];   // start with nums[0] so all-negative arrays work
        for (int i = 1; i < nums.length; i++) {
            cur = Math.max(nums[i], cur + nums[i]);   // extend or restart
            best = Math.max(best, cur);
        }
        return best;
    }

    public static void main(String[] args) {
        int[][] nums = {{-2, 1, -3, 4, -1, 2, 1, -5, 4}, {-3, -1, -2}, {5, 4, -1, 7, 8}};
        long[] expected = {6, -1, 23};
        for (int i = 0; i < nums.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + maxSubArray(nums[i]));
    }
}
