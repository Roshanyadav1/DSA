// #18 Count pairs with given sum
// Approach: one pass with a frequency map; each element pairs with all earlier copies of k - x.
// Time: O(n) average   Space: O(n)
import java.util.HashMap;
import java.util.Map;

public class Solution {
    static long countPairs(int[] arr, int k) {
        Map<Long, Long> freq = new HashMap<>();   // value -> how many times seen so far
        long count = 0;
        for (int x : arr) {
            count += freq.getOrDefault((long) k - x, 0L);   // pair x with every earlier partner
            freq.merge((long) x, 1L, Long::sum);            // insert after the lookup: no self-pairs
        }
        return count;
    }

    public static void main(String[] args) {
        int[][] arrs = {{1, 5, 7, -1, 5}, {1, 1, 1, 1}, {10, 12, 10, 15, -1}};
        int[] ks = {6, 2, 125};
        long[] expected = {3, 6, 0};
        for (int i = 0; i < arrs.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + countPairs(arrs[i], ks[i]));
    }
}
