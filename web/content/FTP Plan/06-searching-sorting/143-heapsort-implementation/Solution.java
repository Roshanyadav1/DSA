// #143 HeapSort implementation
// Approach: build a max-heap in place (bottom-up, O(n)), then repeatedly swap the root (max)
//           to the end of the shrinking heap and sift the new root down.
// Time: O(n log n) always   Space: O(1)   Stable: no
import java.util.Arrays;
import java.util.stream.Collectors;

public class Solution {
    static void swap(int[] a, int i, int j) {
        int t = a[i];
        a[i] = a[j];
        a[j] = t;
    }

    // Sift a[i] down inside the heap a[0..size-1] (iterative, so no recursion stack).
    static void heapify(int[] a, int size, int i) {
        while (true) {
            int largest = i, l = 2 * i + 1, r = 2 * i + 2;
            if (l < size && a[l] > a[largest]) largest = l;
            if (r < size && a[r] > a[largest]) largest = r;
            if (largest == i) return;          // heap property holds
            swap(a, i, largest);
            i = largest;                       // continue sifting from the child
        }
    }

    static void heapSort(int[] a) {
        int n = a.length;
        for (int i = n / 2 - 1; i >= 0; i--) heapify(a, n, i);   // build max-heap
        for (int end = n - 1; end > 0; end--) {
            swap(a, 0, end);                   // max goes to its final position
            heapify(a, end, 0);                // heap now has 'end' elements
        }
    }

    static String toStr(int[] v) {
        return Arrays.stream(v).mapToObj(String::valueOf).collect(Collectors.joining(",", "[", "]"));
    }

    public static void main(String[] args) {
        int[] a = {4, 10, 3, 5, 1};
        heapSort(a);
        System.out.println("expected [1,3,4,5,10] vs got " + toStr(a));

        int[] b = {12, 11, 13, 5, 6, 7};
        heapSort(b);
        System.out.println("expected [5,6,7,11,12,13] vs got " + toStr(b));
    }
}
