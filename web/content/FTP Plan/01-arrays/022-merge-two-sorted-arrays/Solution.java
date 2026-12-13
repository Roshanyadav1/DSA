// #22 Merge two sorted arrays
// Approach: Three pointers filling nums1 from the back, always placing the larger tail element.
// Time    : O(m + n)
// Space   : O(1)
public class Solution {
    static void merge(int[] nums1, int m, int[] nums2, int n) {
        int i = m - 1, j = n - 1, k = m + n - 1;
        while (j >= 0) {                              // leftover nums1 values are already in place
            if (i >= 0 && nums1[i] > nums2[j]) nums1[k--] = nums1[i--];
            else nums1[k--] = nums2[j--];
        }
    }

    static String str(int[] v) {
        StringBuilder s = new StringBuilder("[");
        for (int i = 0; i < v.length; i++) s.append(v[i]).append(i + 1 < v.length ? "," : "");
        return s.append("]").toString();
    }

    public static void main(String[] args) {
        int[][] a = {{1, 2, 3, 0, 0, 0}, {0}, {4, 5, 6, 0, 0, 0}};
        int[] m = {3, 0, 3};
        int[][] b = {{2, 5, 6}, {1}, {1, 2, 3}};
        int[] n = {3, 1, 3};
        int[][] expected = {{1, 2, 2, 3, 5, 6}, {1}, {1, 2, 3, 4, 5, 6}};
        for (int t = 0; t < a.length; t++) {
            merge(a[t], m[t], b[t], n[t]);
            System.out.println("expected " + str(expected[t]) + " vs got " + str(a[t]));
        }
    }
}
