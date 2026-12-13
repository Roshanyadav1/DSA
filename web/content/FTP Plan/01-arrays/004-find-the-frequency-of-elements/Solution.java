// #4 Find the frequency of elements
// Approach: count with a HashMap, then a second pass over the array to emit
//           (value, count) pairs in first-appearance order.
// Time: O(n) average   Space: O(d) for d distinct values
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

public class Solution {
    static List<int[]> frequencies(int[] arr) {
        Map<Integer, Integer> cnt = new HashMap<>();
        for (int x : arr) cnt.merge(x, 1, Integer::sum);
        List<int[]> out = new ArrayList<>();
        for (int x : arr) {
            if (cnt.get(x) > 0) {             // first time we meet x in this pass
                out.add(new int[]{x, cnt.get(x)});
                cnt.put(x, 0);                // mark as emitted so duplicates are skipped
            }
        }
        return out;
    }

    static String show(List<int[]> v) {
        StringBuilder s = new StringBuilder();
        for (int[] p : v) s.append(p[0]).append("->").append(p[1]).append(' ');
        return s.toString();
    }

    public static void main(String[] args) {
        int[][] arrs = {{10, 20, 20, 10, 10, 20, 5, 20}, {1, 1, 1}, {-2, 3, -2}};
        List<List<int[]>> expected = List.of(
            List.of(new int[]{10, 3}, new int[]{20, 4}, new int[]{5, 1}),
            List.of(new int[]{1, 3}),
            List.of(new int[]{-2, 2}, new int[]{3, 1}));
        for (int i = 0; i < arrs.length; i++)
            System.out.println("expected " + show(expected.get(i)) + "vs got " + show(frequencies(arrs[i])));
    }
}
