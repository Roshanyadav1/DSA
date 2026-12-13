// #17 Find equilibrium index
// Approach: total sum plus a running left sum; right sum = total - left - arr[i].
// Time: O(n)   Space: O(1)
public class Solution {
    static int equilibriumIndex(int[] arr) {
        long total = 0, left = 0;
        for (int x : arr) total += x;
        for (int i = 0; i < arr.length; i++) {
            long right = total - left - arr[i];   // arr[i] belongs to neither side
            if (left == right) return i;
            left += arr[i];
        }
        return -1;
    }

    public static void main(String[] args) {
        int[][] arrs = {{-7, 1, 5, 2, -4, 3, 0}, {1, 2, 3}, {1, 7, 3, 6, 5, 6}, {2, 1, -1}};
        int[] expected = {3, -1, 3, 0};
        for (int i = 0; i < arrs.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + equilibriumIndex(arrs[i]));
    }
}
