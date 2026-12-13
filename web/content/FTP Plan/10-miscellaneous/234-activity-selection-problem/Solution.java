// #234 Activity Selection Problem
// Approach: Greedy by earliest finish time. Sort activities by finish; take an activity if it
//           starts strictly after the last chosen one finished (GFG convention).
// Time    : O(n log n)
// Space   : O(n)
import java.util.Arrays;

public class Solution {
    static int activitySelection(int[] start, int[] finish) {
        int n = start.length;
        int[][] acts = new int[n][];                       // {finish, start} -> sorts by finish
        for (int i = 0; i < n; i++) acts[i] = new int[]{finish[i], start[i]};
        Arrays.sort(acts, (a, b) -> a[0] != b[0] ? Integer.compare(a[0], b[0]) : Integer.compare(a[1], b[1]));
        int count = 0;
        long lastEnd = Long.MIN_VALUE;
        for (int[] a : acts) {
            if (a[1] > lastEnd) {                          // no overlap with the last chosen one
                count++;
                lastEnd = a[0];
            }
        }
        return count;
    }

    public static void main(String[] args) {
        System.out.println("expected 4 vs got " + activitySelection(new int[]{1, 3, 0, 5, 8, 5}, new int[]{2, 4, 6, 7, 9, 9}));
        System.out.println("expected 1 vs got " + activitySelection(new int[]{10, 12, 20}, new int[]{20, 25, 30}));
        System.out.println("expected 3 vs got " + activitySelection(new int[]{1, 3, 5}, new int[]{2, 4, 6}));
    }
}
