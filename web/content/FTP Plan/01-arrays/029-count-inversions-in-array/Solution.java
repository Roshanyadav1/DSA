// #29 Count inversions in array
// Approach: Merge sort; while merging two sorted halves, when a right element wins, all
//           remaining left elements form inversions with it (add mid - i + 1).
// Time    : O(n log n)
// Space   : O(n)
public class Solution {
    static long sortCount(int[] a, int[] tmp, int l, int r) {
        if (l >= r) return 0;
        int mid = l + (r - l) / 2;
        long cnt = sortCount(a, tmp, l, mid) + sortCount(a, tmp, mid + 1, r);
        int i = l, j = mid + 1, k = l;
        while (i <= mid && j <= r) {
            if (a[i] <= a[j]) tmp[k++] = a[i++];   // equal values are NOT inversions
            else {
                cnt += mid - i + 1;                // a[i..mid] are all > a[j]
                tmp[k++] = a[j++];
            }
        }
        while (i <= mid) tmp[k++] = a[i++];
        while (j <= r) tmp[k++] = a[j++];
        for (int x = l; x <= r; x++) a[x] = tmp[x];
        return cnt;
    }

    static long countInversions(int[] input) {
        if (input.length == 0) return 0;
        int[] a = input.clone();                   // copy: sorting must not touch the caller's data
        return sortCount(a, new int[a.length], 0, a.length - 1);
    }

    public static void main(String[] args) {
        int[][] arrs = {{2, 4, 1, 3, 5}, {5, 4, 3, 2, 1}, {1, 2, 3}, {2, 2, 1}};
        long[] expected = {3, 10, 0, 2};
        for (int i = 0; i < arrs.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + countInversions(arrs[i]));
    }
}
