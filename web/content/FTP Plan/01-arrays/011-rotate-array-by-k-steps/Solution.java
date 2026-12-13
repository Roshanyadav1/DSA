// #11 Rotate array by k steps
// Approach: three reversals. Reverse all, then reverse the first k, then reverse the rest.
// Time: O(n)   Space: O(1)
public class Solution {
    // reverse nums[l..r] inclusive
    static void reverse(int[] a, int l, int r) {
        while (l < r) {
            int t = a[l];
            a[l++] = a[r];
            a[r--] = t;
        }
    }

    static void rotateRight(int[] nums, int k) {
        int n = nums.length;
        if (n == 0) return;
        k %= n;                               // rotating by n is a no-op
        reverse(nums, 0, n - 1);              // [A B] -> [B' A']
        reverse(nums, 0, k - 1);              // B' -> B
        reverse(nums, k, n - 1);              // A' -> A  => [B A]
    }

    static String str(int[] v) {
        StringBuilder s = new StringBuilder("[");
        for (int i = 0; i < v.length; i++) s.append(v[i]).append(i + 1 < v.length ? "," : "");
        return s.append("]").toString();
    }

    public static void main(String[] args) {
        int[][] nums = {{1, 2, 3, 4, 5, 6, 7}, {1, 2}, {-1, -100, 3, 99}};
        int[] ks = {3, 5, 2};
        int[][] expected = {{5, 6, 7, 1, 2, 3, 4}, {2, 1}, {3, 99, -1, -100}};
        for (int i = 0; i < nums.length; i++) {
            rotateRight(nums[i], ks[i]);
            System.out.println("expected " + str(expected[i]) + " vs got " + str(nums[i]));
        }
    }
}
