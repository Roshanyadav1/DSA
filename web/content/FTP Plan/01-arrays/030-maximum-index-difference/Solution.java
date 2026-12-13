// #30 Maximum index difference
// Approach: Prefix minimums (best left ends) and suffix maximums (best right ends), then a
//           two-pointer sweep: extend j while LMin[i] <= RMax[j], else advance i.
// Time    : O(n)
// Space   : O(n)
public class Solution {
    static int maxIndexDiff(int[] a) {
        int n = a.length;
        if (n == 0) return 0;
        int[] lmin = new int[n], rmax = new int[n];
        lmin[0] = a[0];
        for (int i = 1; i < n; i++) lmin[i] = Math.min(lmin[i - 1], a[i]);
        rmax[n - 1] = a[n - 1];
        for (int j = n - 2; j >= 0; j--) rmax[j] = Math.max(rmax[j + 1], a[j]);

        int i = 0, j = 0, best = 0;
        while (i < n && j < n) {
            if (lmin[i] <= rmax[j]) {      // some a[x <= i] <= some a[y >= j]: span is valid
                best = Math.max(best, j - i);
                j++;                       // try to stretch further right
            } else {
                i++;                       // left value too large, look for a smaller minimum
            }
        }
        return best;
    }

    public static void main(String[] args) {
        int[][] arrs = {{34, 8, 10, 3, 2, 80, 30, 33, 1}, {9, 2, 1}, {1, 2, 3, 4}, {6, 0, 8, 2, 1, 5}};
        int[] expected = {6, 0, 3, 4};
        for (int i = 0; i < arrs.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + maxIndexDiff(arrs[i]));
    }
}
