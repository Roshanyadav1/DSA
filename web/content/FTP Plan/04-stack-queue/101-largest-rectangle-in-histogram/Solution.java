// #101 Largest rectangle in histogram
// Approach: monotonic increasing stack of indices. When bar i is shorter than the top bar,
//           the top bar can no longer extend right: pop it and compute its rectangle using
//           right boundary i and left boundary = new stack top. A sentinel height 0 at i = n
//           flushes the stack at the end.
// Time    : O(n) - each index pushed/popped once
// Space   : O(n)
import java.util.ArrayDeque;
import java.util.Deque;

public class Solution {
    static long largestRectangle(int[] h) {
        int n = h.length;
        Deque<Integer> st = new ArrayDeque<>();   // indices with increasing heights
        long best = 0;
        for (int i = 0; i <= n; i++) {
            int cur = (i == n) ? 0 : h[i];        // sentinel 0 pops everything at the end
            while (!st.isEmpty() && h[st.peek()] >= cur) {
                int height = h[st.pop()];
                int left = st.isEmpty() ? -1 : st.peek();   // first shorter bar on the left
                long width = i - left - 1;                  // bars strictly between left and i
                best = Math.max(best, height * width);      // long arithmetic via width
            }
            st.push(i);
        }
        return best;
    }

    public static void main(String[] args) {
        System.out.println("[2,1,5,6,2,3]: expected 10 vs got " + largestRectangle(new int[]{2, 1, 5, 6, 2, 3}));
        System.out.println("[2,4]:         expected 4 vs got " + largestRectangle(new int[]{2, 4}));
    }
}
