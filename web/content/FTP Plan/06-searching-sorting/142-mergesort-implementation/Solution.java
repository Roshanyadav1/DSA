// #142 MergeSort implementation
// Approach: split in half, sort both halves recursively, merge them with two pointers into a
//           shared buffer. "<=" in the merge keeps equal elements in order (stable).
// Time: O(n log n) always   Space: O(n) buffer + O(log n) stack
import java.util.Arrays;
import java.util.stream.Collectors;

public class Solution {
    static void mergeSort(int[] a, int[] tmp, int lo, int hi) {
        if (lo >= hi) return;
        int mid = lo + (hi - lo) / 2;
        mergeSort(a, tmp, lo, mid);
        mergeSort(a, tmp, mid + 1, hi);
        int i = lo, j = mid + 1, k = lo;
        while (i <= mid && j <= hi)
            tmp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];   // <= : take left on ties -> stable
        while (i <= mid) tmp[k++] = a[i++];                // leftovers from the left half
        while (j <= hi) tmp[k++] = a[j++];                 // leftovers from the right half
        for (int t = lo; t <= hi; t++) a[t] = tmp[t];
    }

    static void sortArray(int[] a) {
        int[] tmp = new int[a.length];         // one buffer reused by every merge
        mergeSort(a, tmp, 0, a.length - 1);
    }

    static String toStr(int[] v) {
        return Arrays.stream(v).mapToObj(String::valueOf).collect(Collectors.joining(",", "[", "]"));
    }

    public static void main(String[] args) {
        int[] a = {38, 27, 43, 3, 9, 82, 10};
        sortArray(a);
        System.out.println("expected [3,9,10,27,38,43,82] vs got " + toStr(a));

        int[] b = {5, 1, 1, 2, 0, 0};
        sortArray(b);
        System.out.println("expected [0,0,1,1,2,5] vs got " + toStr(b));
    }
}
