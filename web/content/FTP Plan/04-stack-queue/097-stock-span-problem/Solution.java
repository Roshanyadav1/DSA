// #97 Stock span problem
// Approach: monotonic stack of indices with strictly decreasing prices. For day i, pop all days
//           with price <= price[i]; the remaining top is the previous greater day `p`, so
//           span = i - p (or i + 1 if the stack is empty).
// Time    : O(n) - each index pushed/popped once
// Space   : O(n)
import java.util.ArrayDeque;
import java.util.Deque;

public class Solution {
    static int[] stockSpan(int[] price) {
        int n = price.length;
        int[] span = new int[n];
        Deque<Integer> st = new ArrayDeque<>();   // indices of days that are still "previous greater" candidates
        for (int i = 0; i < n; i++) {
            while (!st.isEmpty() && price[st.peek()] <= price[i]) st.pop();
            span[i] = st.isEmpty() ? i + 1 : i - st.peek();   // distance to previous greater day
            st.push(i);
        }
        return span;
    }

    static String show(int[] v) {
        StringBuilder s = new StringBuilder("[");
        for (int i = 0; i < v.length; i++) s.append(i > 0 ? "," : "").append(v[i]);
        return s.append("]").toString();
    }

    public static void main(String[] args) {
        System.out.println("expected [1,1,1,2,1,4,6] vs got "
                + show(stockSpan(new int[]{100, 80, 60, 70, 60, 75, 85})));
        System.out.println("expected [1,2,3] vs got " + show(stockSpan(new int[]{10, 20, 30})));
    }
}
