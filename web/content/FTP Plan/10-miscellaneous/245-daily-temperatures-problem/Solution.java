// #245 Daily Temperatures Problem
// Approach: Monotonic (decreasing) stack of indices still waiting for a warmer day. When today
//           is warmer than the top, today answers it: ans[top] = i - top. Then push today.
// Time    : O(n) (each index pushed and popped at most once)
// Space   : O(n)
import java.util.ArrayDeque;
import java.util.Arrays;
import java.util.Deque;

public class Solution {
    static int[] dailyTemperatures(int[] t) {
        int n = t.length;
        int[] ans = new int[n];                      // leftovers keep 0 (no warmer day)
        Deque<Integer> st = new ArrayDeque<>();      // indices, temps decreasing
        for (int i = 0; i < n; i++) {
            while (!st.isEmpty() && t[i] > t[st.peek()]) {   // strictly warmer resolves waiting days
                int top = st.pop();
                ans[top] = i - top;
            }
            st.push(i);
        }
        return ans;
    }

    // format like [1,2,3] (no spaces)
    static String show(int[] v) {
        return Arrays.toString(v).replace(" ", "");
    }

    public static void main(String[] args) {
        System.out.println("expected [1,1,4,2,1,1,0,0] vs got " + show(dailyTemperatures(new int[]{73, 74, 75, 71, 69, 72, 76, 73})));
        System.out.println("expected [1,1,1,0]         vs got " + show(dailyTemperatures(new int[]{30, 40, 50, 60})));
        System.out.println("expected [0,0,0]           vs got " + show(dailyTemperatures(new int[]{50, 50, 40})));
    }
}
