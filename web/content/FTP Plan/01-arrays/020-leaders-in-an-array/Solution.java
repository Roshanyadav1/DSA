// #20 Leaders in an array
// Approach: scan right to left keeping the max seen so far; arr[i] >= maxRight means a leader.
// Time: O(n)   Space: O(1) extra (besides the output)
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

public class Solution {
    static List<Integer> leaders(int[] arr) {
        List<Integer> res = new ArrayList<>();
        int maxRight = Integer.MIN_VALUE;
        for (int i = arr.length - 1; i >= 0; i--) {
            if (arr[i] >= maxRight) {         // at least everything to its right
                res.add(arr[i]);
                maxRight = arr[i];
            }
        }
        Collections.reverse(res);             // they were collected right to left
        return res;
    }

    static String str(List<Integer> v) {
        StringBuilder s = new StringBuilder("[");
        for (int i = 0; i < v.size(); i++) s.append(v.get(i)).append(i + 1 < v.size() ? "," : "");
        return s.append("]").toString();
    }

    public static void main(String[] args) {
        int[][] arrs = {{16, 17, 4, 3, 5, 2}, {10, 4, 2, 4, 1}, {1, 2, 3}};
        List<List<Integer>> expected = List.of(List.of(17, 5, 2), List.of(10, 4, 4, 1), List.of(3));
        for (int i = 0; i < arrs.length; i++)
            System.out.println("expected " + str(expected.get(i)) + " vs got " + str(leaders(arrs[i])));
    }
}
