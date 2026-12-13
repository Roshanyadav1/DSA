// #235 Minimum Difference Pair
// Approach: Sort; the closest pair must be adjacent in sorted order. One pass over adjacent
//           gaps keeps the best gap and the list of pairs achieving it (reset on a new best).
// Time    : O(n log n)
// Space   : O(1) extra besides the output
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Solution {
    // result: best gap + list of {a, b} pairs
    static final class Result {
        final long best;
        final List<int[]> pairs;
        Result(long best, List<int[]> pairs) { this.best = best; this.pairs = pairs; }
    }

    static Result minDiffPairs(int[] input) {
        int[] arr = input.clone();
        Arrays.sort(arr);
        long best = Long.MAX_VALUE;
        List<int[]> pairs = new ArrayList<>();
        for (int i = 0; i + 1 < arr.length; i++) {
            long gap = (long) arr[i + 1] - arr[i];            // long: avoid overflow
            if (gap < best) { best = gap; pairs.clear(); }     // new best -> restart list
            if (gap == best) pairs.add(new int[]{arr[i], arr[i + 1]});
        }
        return new Result(best, pairs);
    }

    static String show(List<int[]> v) {
        StringBuilder s = new StringBuilder("[");
        for (int i = 0; i < v.size(); i++)
            s.append(i > 0 ? "," : "").append("[").append(v.get(i)[0]).append(",").append(v.get(i)[1]).append("]");
        return s.append("]").toString();
    }

    public static void main(String[] args) {
        Result r1 = minDiffPairs(new int[]{2, 4, 5, 9, 7});
        System.out.println("expected 1 [[4,5]] vs got " + r1.best + " " + show(r1.pairs));
        Result r2 = minDiffPairs(new int[]{4, 2, 1, 3});
        System.out.println("expected 1 [[1,2],[2,3],[3,4]] vs got " + r2.best + " " + show(r2.pairs));
        Result r3 = minDiffPairs(new int[]{3, 8, -10, 23, 19, -4, -14, 27});
        System.out.println("expected 4 [[-14,-10],[19,23],[23,27]] vs got " + r3.best + " " + show(r3.pairs));
    }
}
