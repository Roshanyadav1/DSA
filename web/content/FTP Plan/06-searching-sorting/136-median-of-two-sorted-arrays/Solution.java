// #136 Median of two sorted arrays
// Approach: binary search the cut position i in the smaller array; j = half - i in the other.
//           A cut is valid when aL <= bR and bL <= aR; the median comes from those 4 border values.
// Time: O(log(min(m, n)))   Space: O(1)
public class Solution {
    static double findMedian(int[] A, int[] B) {
        if (A.length > B.length) return findMedian(B, A);   // search over the smaller array
        int m = A.length, n = B.length;
        int half = (m + n + 1) / 2;                          // left half gets the extra element
        int lo = 0, hi = m;
        while (lo <= hi) {
            int i = lo + (hi - lo) / 2;                      // take i from A
            int j = half - i;                                // and j from B
            int aL = (i == 0) ? Integer.MIN_VALUE : A[i - 1];
            int aR = (i == m) ? Integer.MAX_VALUE : A[i];
            int bL = (j == 0) ? Integer.MIN_VALUE : B[j - 1];
            int bR = (j == n) ? Integer.MAX_VALUE : B[j];
            if (aL <= bR && bL <= aR) {                      // correct partition
                if ((m + n) % 2 == 1) return Math.max(aL, bL);
                return ((long) Math.max(aL, bL) + Math.min(aR, bR)) / 2.0;
            }
            if (aL > bR) hi = i - 1;                         // too many taken from A
            else lo = i + 1;                                 // too few taken from A
        }
        return 0.0;  // unreachable for valid input
    }

    public static void main(String[] args) {
        System.out.printf("[1,3] [2]:     expected 2.0 vs got %.1f%n", findMedian(new int[] {1, 3}, new int[] {2}));
        System.out.printf("[1,2] [3,4]:   expected 2.5 vs got %.1f%n", findMedian(new int[] {1, 2}, new int[] {3, 4}));
        System.out.printf("[] [5]:        expected 5.0 vs got %.1f%n", findMedian(new int[0], new int[] {5}));
    }
}
