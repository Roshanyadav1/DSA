// #102 Sliding window maximum using deque
// Approach: deque of indices whose values are strictly decreasing front -> back.
//           For each i: drop the front if it left the window, pop smaller values from the back
//           (they can never be a max while a[i] is in the window), push i. Front = window max.
// Time    : O(n) - each index enters and leaves the deque once
// Space   : O(k) for the deque
import java.util.ArrayDeque;
import java.util.Deque;

public class Solution {
    static int[] maxSlidingWindow(int[] a, int k) {
        Deque<Integer> dq = new ArrayDeque<>();
        int[] res = new int[a.length - k + 1];
        int r = 0;
        for (int i = 0; i < a.length; i++) {
            if (!dq.isEmpty() && dq.peekFirst() <= i - k) dq.pollFirst();      // out of window [i-k+1, i]
            while (!dq.isEmpty() && a[dq.peekLast()] <= a[i]) dq.pollLast();   // dominated by a[i]
            dq.addLast(i);
            if (i >= k - 1) res[r++] = a[dq.peekFirst()];                      // first full window at i=k-1
        }
        return res;
    }

    static String show(int[] v) {
        StringBuilder s = new StringBuilder("[");
        for (int i = 0; i < v.length; i++) s.append(i > 0 ? "," : "").append(v[i]);
        return s.append("]").toString();
    }

    public static void main(String[] args) {
        System.out.println("k=3: expected [3,3,5,5,6,7] vs got "
                + show(maxSlidingWindow(new int[]{1, 3, -1, -3, 5, 3, 6, 7}, 3)));
        System.out.println("k=1: expected [1] vs got " + show(maxSlidingWindow(new int[]{1}, 1)));
    }
}
