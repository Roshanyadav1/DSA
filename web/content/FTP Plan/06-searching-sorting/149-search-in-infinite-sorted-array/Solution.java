// #149 Search in infinite sorted array
// Approach: exponential search. Double hi until get(hi) >= target, then binary search [lo, hi].
//           Reads past the real end return Integer.MAX_VALUE, which behaves like "too big".
// Time: O(log p), p = target's position   Space: O(1)
public class Solution {
    // Simulates an array of unknown size: we may only call get(i).
    static class ArrayReader {
        private final int[] data;

        ArrayReader(int[] data) {
            this.data = data;
        }

        int get(long i) {
            return i < data.length ? data[(int) i] : Integer.MAX_VALUE;
        }
    }

    static long searchInfinite(ArrayReader r, int target) {
        long lo = 0, hi = 1;
        while (r.get(hi) < target) {   // expand window: [hi+1, 2*hi]
            lo = hi + 1;
            hi *= 2;
        }
        while (lo <= hi) {             // ordinary binary search on [lo, hi]
            long mid = lo + (hi - lo) / 2;
            int v = r.get(mid);
            if (v == target) return mid;
            if (v < target) lo = mid + 1;
            else hi = mid - 1;
        }
        return -1;
    }

    public static void main(String[] args) {
        ArrayReader r = new ArrayReader(new int[] {3, 5, 7, 9, 10, 90, 100, 130, 140, 160, 170});
        System.out.println("target 10:  expected 4 vs got " + searchInfinite(r, 10));
        System.out.println("target 11:  expected -1 vs got " + searchInfinite(r, 11));
        System.out.println("target 170: expected 10 vs got " + searchInfinite(r, 170));
        System.out.println("target 3:   expected 0 vs got " + searchInfinite(r, 3));
    }
}
