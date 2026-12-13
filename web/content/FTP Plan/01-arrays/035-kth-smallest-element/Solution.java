// #35 Kth smallest element (Heap method)
// Approach: max-heap of size k keeps the k smallest values; its top is the k-th smallest.
// Time: O(n log k)   Space: O(k)
import java.util.Collections;
import java.util.PriorityQueue;

public class Solution {
    static int kthSmallest(int[] arr, int k) {
        PriorityQueue<Integer> pq = new PriorityQueue<>(Collections.reverseOrder());   // max-heap
        for (int x : arr) {
            pq.add(x);
            if (pq.size() > k) pq.poll();      // evict the largest: it is not among the k smallest
        }
        return pq.peek();
    }

    public static void main(String[] args) {
        int[][] arrs = {{7, 10, 4, 3, 20, 15}, {7, 10, 4, 20, 15}, {2, 2, 1}};
        int[] ks = {3, 4, 2};
        int[] expected = {7, 15, 2};
        for (int i = 0; i < arrs.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + kthSmallest(arrs[i], ks[i]));
    }
}
