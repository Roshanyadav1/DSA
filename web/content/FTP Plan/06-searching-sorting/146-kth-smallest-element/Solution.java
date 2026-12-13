// #146 Kth smallest element (Quickselect)
// Approach: Lomuto partition with a random pivot puts the pivot at its final index p. Keep only
//           the side that contains index k-1 (iterative, no recursion).
// Time: O(n) expected, O(n^2) worst   Space: O(1) extra (works on a copy of the input)
import java.util.Random;

public class Solution {
    static final Random RNG = new Random(2024);   // fixed seed -> reproducible runs

    static void swap(int[] a, int i, int j) {
        int t = a[i];
        a[i] = a[j];
        a[j] = t;
    }

    static int partitionLomuto(int[] a, int lo, int hi) {
        int r = lo + RNG.nextInt(hi - lo + 1);  // random index in [lo, hi]
        swap(a, r, hi);                         // random pivot at the end
        int pivot = a[hi], i = lo;              // a[lo..i-1] < pivot
        for (int j = lo; j < hi; j++)
            if (a[j] < pivot) swap(a, i++, j);
        swap(a, i, hi);
        return i;                               // pivot's final sorted index
    }

    static int kthSmallest(int[] input, int k) {
        int[] a = input.clone();                // copy: caller's array stays intact
        int lo = 0, hi = a.length - 1, target = k - 1;
        while (lo <= hi) {
            int p = partitionLomuto(a, lo, hi);
            if (p == target) return a[p];
            if (p < target) lo = p + 1;         // answer is right of the pivot
            else hi = p - 1;                    // answer is left of the pivot
        }
        return -1;                              // only if k is out of range
    }

    public static void main(String[] args) {
        System.out.println("[7,10,4,3,20,15] k=3: expected 7 vs got " + kthSmallest(new int[] {7, 10, 4, 3, 20, 15}, 3));
        System.out.println("[7,10,4,20,15] k=4:   expected 15 vs got " + kthSmallest(new int[] {7, 10, 4, 20, 15}, 4));
        System.out.println("[5,5,5,1] k=2:        expected 5 vs got " + kthSmallest(new int[] {5, 5, 5, 1}, 2));
    }
}
