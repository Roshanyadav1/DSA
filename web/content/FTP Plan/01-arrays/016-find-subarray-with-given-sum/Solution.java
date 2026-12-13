// #16 Find subarray with given sum
// Approach: variable sliding window (valid because all values are non-negative).
//           Grow the window on the right and shrink it from the left while the sum is too big.
// Time: O(n)   Space: O(1)

public class Solution {
    static int[] subarraySum(int[] arr, long s) {
        long sum = 0;
        int l = 0;
        for (int r = 0; r < arr.length; r++) {
            sum += arr[r];
            while (sum > s && l <= r) sum -= arr[l++];    // too big, so shrink from the left
            if (sum == s && l <= r) return new int[]{l, r};   // l <= r rejects an empty window
        }
        return new int[]{-1};
    }

    static String str(int[] v) {
        StringBuilder out = new StringBuilder("[");
        for (int i = 0; i < v.length; i++) out.append(v[i]).append(i + 1 < v.length ? "," : "");
        return out.append("]").toString();
    }

    public static void main(String[] args) {
        int[][] arrs = {{1, 2, 3, 7, 5}, {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, {1, 2, 3, 4}, {5, 0, 3}};
        long[] ss = {12, 15, 0, 0};
        int[][] expected = {{1, 3}, {0, 4}, {-1}, {1, 1}};
        for (int i = 0; i < arrs.length; i++)
            System.out.println("expected " + str(expected[i]) + " vs got " + str(subarraySum(arrs[i], ss[i])));
    }
}
