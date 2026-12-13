// #31 Median of two sorted arrays
// Approach: binary search on how many elements the left half takes from the shorter array.
//           A cut (i from A, j = half - i from B) is valid when A[i-1] <= B[j] and B[j-1] <= A[i].
// Time: O(log(min(m, n)))   Space: O(1)
public class Solution {
    static double findMedianSortedArrays(int[] a, int[] b) {
        if (a.length > b.length) return findMedianSortedArrays(b, a); // search the shorter array
        int m = a.length, n = b.length;
        int half = (m + n + 1) / 2;          // left half gets the extra element when total is odd
        int lo = 0, hi = m;
        while (lo <= hi) {
            int i = (lo + hi) / 2;           // elements taken from a
            int j = half - i;                // elements taken from b
            long al = (i == 0) ? Long.MIN_VALUE : a[i - 1];
            long ar = (i == m) ? Long.MAX_VALUE : a[i];
            long bl = (j == 0) ? Long.MIN_VALUE : b[j - 1];
            long br = (j == n) ? Long.MAX_VALUE : b[j];
            if (al > br) hi = i - 1;         // took too many from a
            else if (bl > ar) lo = i + 1;    // took too few from a
            else {
                if ((m + n) % 2 == 1) return (double) Math.max(al, bl);
                return (Math.max(al, bl) + Math.min(ar, br)) / 2.0;
            }
        }
        return 0.0; // unreachable for sorted input
    }

    public static void main(String[] args) {
        int[][] as = {{1, 3}, {1, 2}, {}, {1, 2, 3}};
        int[][] bs = {{2}, {3, 4}, {5}, {10, 20, 30, 40}};
        double[] expected = {2.0, 2.5, 5.0, 10.0};
        for (int i = 0; i < as.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + findMedianSortedArrays(as[i], bs[i]));
    }
}
