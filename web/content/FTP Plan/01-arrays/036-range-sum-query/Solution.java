// #36 Range sum query (Prefix/Suffix)
// Approach: precompute prefix sums pre[i] = sum(nums[0..i-1]) and suffix sums suf[i] = sum(nums[i..n-1]).
//           sum(l, r) = pre[r+1] - pre[l] = suf[l] - suf[r+1].
// Time: O(n) build, O(1) per query   Space: O(n)
public class Solution {
    static class NumArray {
        private final long[] pre, suf;

        NumArray(int[] nums) {
            int n = nums.length;
            pre = new long[n + 1];
            suf = new long[n + 1];
            for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + nums[i];       // leading 0 avoids l == 0 branch
            for (int i = n - 1; i >= 0; i--) suf[i] = suf[i + 1] + nums[i];  // trailing 0 avoids r == n-1 branch
        }

        long sumRange(int l, int r) { return pre[r + 1] - pre[l]; }

        long sumRangeSuffix(int l, int r) { return suf[l] - suf[r + 1]; }
    }

    public static void main(String[] args) {
        NumArray na = new NumArray(new int[]{-2, 0, 3, -5, 2, -1});
        int[][] queries = {{0, 2, 1}, {2, 5, -1}, {0, 5, -3}, {3, 3, -5}};   // l, r, expected
        for (int[] q : queries)
            System.out.println("sumRange(" + q[0] + ", " + q[1] + "): expected " + q[2] + " vs got "
                + na.sumRange(q[0], q[1]) + " (suffix: " + na.sumRangeSuffix(q[0], q[1]) + ")");
    }
}
