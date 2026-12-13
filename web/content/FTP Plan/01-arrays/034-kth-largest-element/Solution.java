// #34 Kth largest element
// Approach: min-heap holding the k largest values seen so far; its top is the k-th largest.
// Time: O(n log k)   Space: O(k)
import java.util.PriorityQueue;

public class Solution {
    static int findKthLargest(int[] nums, int k) {
        PriorityQueue<Integer> pq = new PriorityQueue<>();   // min-heap (natural order)
        for (int x : nums) {
            pq.add(x);
            if (pq.size() > k) pq.poll();                    // drop the smallest: it is not in the top k
        }
        return pq.peek();
    }

    public static void main(String[] args) {
        int[][] nums = {{3, 2, 1, 5, 6, 4}, {3, 2, 3, 1, 2, 4, 5, 5, 6}, {7}};
        int[] ks = {2, 4, 1};
        int[] expected = {5, 4, 7};
        for (int i = 0; i < nums.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + findKthLargest(nums[i], ks[i]));
    }
}
