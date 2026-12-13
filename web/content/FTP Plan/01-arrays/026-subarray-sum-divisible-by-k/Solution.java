// #26 Subarray sum divisible by k
// Approach: Prefix sums; two prefixes with the same remainder mod k bound a valid subarray.
//           Count remainders seen so far.
// Time    : O(n)
// Space   : O(k)
public class Solution {
    static long subarraysDivByK(int[] nums, int k) {
        long[] cnt = new long[k];
        cnt[0] = 1;                              // empty prefix has remainder 0
        long sum = 0, ans = 0;
        for (int x : nums) {
            sum += x;
            int r = (int) (((sum % k) + k) % k); // Java % can be negative: normalize to [0, k)
            ans += cnt[r];                       // pair with every earlier equal remainder
            cnt[r]++;
        }
        return ans;
    }

    public static void main(String[] args) {
        int[][] nums = {{4, 5, 0, -2, -3, 1}, {5}, {-1, 2, 9}};
        int[] ks = {5, 9, 2};
        long[] expected = {7, 0, 2};
        for (int i = 0; i < nums.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + subarraysDivByK(nums[i], ks[i]));
    }
}
