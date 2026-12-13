// #28 Minimum swaps to sort array
// Approach: Sort (value, index) pairs to learn each element's target, then decompose the
//           permutation into cycles; a cycle of length L costs L - 1 swaps.
// Time    : O(n log n)
// Space   : O(n)
import java.util.Arrays;

public class Solution {
    static int minSwaps(int[] a) {
        int n = a.length;
        int[][] pos = new int[n][];
        for (int i = 0; i < n; i++) pos[i] = new int[]{a[i], i};
        // sort by value, then index (same ordering as pair<int,int>)
        Arrays.sort(pos, (p, q) -> p[0] != q[0] ? Integer.compare(p[0], q[0]) : Integer.compare(p[1], q[1]));
        // pos[i][1] = where the element for slot i sits now

        boolean[] visited = new boolean[n];
        int swaps = 0;
        for (int i = 0; i < n; i++) {
            if (visited[i] || pos[i][1] == i) continue;   // done, or already in place
            int len = 0, j = i;
            while (!visited[j]) {              // walk the cycle through target indices
                visited[j] = true;
                j = pos[j][1];
                len++;
            }
            swaps += len - 1;
        }
        return swaps;
    }

    public static void main(String[] args) {
        int[][] arrs = {{4, 3, 2, 1}, {1, 5, 4, 3, 2}, {2, 8, 5, 4}, {1, 2, 3}};
        int[] expected = {2, 2, 1, 0};
        for (int i = 0; i < arrs.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + minSwaps(arrs[i]));
    }
}
