// #141 QuickSort implementation
// Approach: randomized pivot + Lomuto partition. The pivot lands at its final index; recurse
//           on both sides.
// Time: O(n log n) average, O(n^2) worst   Space: O(log n) average stack   Stable: no
import java.util.Random;
import java.util.stream.Collectors;
import java.util.Arrays;

public class Solution {
    static final Random RNG = new Random(12345);   // fixed seed -> reproducible runs

    static void swap(int[] a, int i, int j) {
        int t = a[i];
        a[i] = a[j];
        a[j] = t;
    }

    static int partitionLomuto(int[] a, int lo, int hi) {
        int r = lo + RNG.nextInt(hi - lo + 1);  // random index in [lo, hi]
        swap(a, r, hi);                         // random pivot moved to the end
        int pivot = a[hi], i = lo;              // invariant: a[lo..i-1] < pivot
        for (int j = lo; j < hi; j++)
            if (a[j] < pivot) swap(a, i++, j);
        swap(a, i, hi);                         // pivot goes to its final position
        return i;
    }

    static void quickSort(int[] a, int lo, int hi) {
        if (lo >= hi) return;                   // 0 or 1 element: already sorted
        int p = partitionLomuto(a, lo, hi);
        quickSort(a, lo, p - 1);                // p is final, so exclude it
        quickSort(a, p + 1, hi);
    }

    static String toStr(int[] v) {
        return Arrays.stream(v).mapToObj(String::valueOf).collect(Collectors.joining(",", "[", "]"));
    }

    public static void main(String[] args) {
        int[] a = {10, 80, 30, 90, 40, 50, 70};
        quickSort(a, 0, a.length - 1);
        System.out.println("expected [10,30,40,50,70,80,90] vs got " + toStr(a));

        int[] b = {2, 2, 2, 1};
        quickSort(b, 0, b.length - 1);
        System.out.println("expected [1,2,2,2] vs got " + toStr(b));
    }
}
