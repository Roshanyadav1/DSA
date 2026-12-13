// #32 Sliding window maximum
// Approach: monotonic decreasing deque of indices; the front is the max of the current window.
// Time: O(n)   Space: O(k)
import java.util.ArrayDeque;
import java.util.Deque;

public class Solution {
    static int[] maxSlidingWindow(int[] nums, int k) {
        Deque<Integer> dq = new ArrayDeque<>();   // indices, values strictly decreasing front -> back
        int[] res = new int[Math.max(0, nums.length - k + 1)];
        int idx = 0;
        for (int i = 0; i < nums.length; i++) {
            if (!dq.isEmpty() && dq.peekFirst() <= i - k) dq.pollFirst();           // left the window
            while (!dq.isEmpty() && nums[dq.peekLast()] <= nums[i]) dq.pollLast();  // can never be max now
            dq.addLast(i);
            if (i >= k - 1) res[idx++] = nums[dq.peekFirst()];
        }
        return res;
    }

    static String str(int[] v) {
        StringBuilder s = new StringBuilder("[");
        for (int i = 0; i < v.length; i++) s.append(v[i]).append(i + 1 < v.length ? ", " : "");
        return s.append("]").toString();
    }

    public static void main(String[] args) {
        int[][] nums = {{1, 3, -1, -3, 5, 3, 6, 7}, {1}, {9, 8, 7, 6}};
        int[] ks = {3, 1, 2};
        int[][] expected = {{3, 3, 5, 5, 6, 7}, {1}, {9, 8, 7}};
        for (int i = 0; i < nums.length; i++)
            System.out.println("expected " + str(expected[i]) + " vs got " + str(maxSlidingWindow(nums[i], ks[i])));
    }
}
