// #133 Count occurrences using binary search
// Approach: count = upperBound(x) - lowerBound(x), both found with half-open binary search.
// Time: O(log n)   Space: O(1)
public class Solution {
    // First index i with arr[i] >= x (or n). If strict, first index with arr[i] > x.
    static int bound(int[] arr, int x, boolean strict) {
        int lo = 0, hi = arr.length;           // answer lies in [lo, hi]
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            boolean goRight = strict ? arr[mid] <= x : arr[mid] < x;
            if (goRight) lo = mid + 1;         // mid is too small to be the answer
            else hi = mid;                     // mid could be the answer
        }
        return lo;
    }

    static int countOccurrences(int[] arr, int x) {
        return bound(arr, x, true) - bound(arr, x, false);
    }

    public static void main(String[] args) {
        int[] arr = {1, 1, 2, 2, 2, 2, 3};
        System.out.println("x=2: expected 4 vs got " + countOccurrences(arr, 2));
        System.out.println("x=4: expected 0 vs got " + countOccurrences(arr, 4));
        System.out.println("x=1: expected 2 vs got " + countOccurrences(arr, 1));
    }
}
