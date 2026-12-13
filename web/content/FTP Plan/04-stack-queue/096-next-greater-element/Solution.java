// #96 Next greater element
// Approach: scan right to left with a monotonic stack (values decrease from bottom to top)
//           holding candidate values. Pop everything <= a[i] (they can never be the answer for anyone
//           to the left of i, because a[i] is closer and at least as big). The top is the answer.
// Time    : O(n) - each element is pushed and popped at most once
// Space   : O(n)
import java.util.ArrayDeque;
import java.util.Arrays;
import java.util.Deque;

public class Solution {
    static int[] nextGreater(int[] a) {
        int n = a.length;
        int[] res = new int[n];
        Arrays.fill(res, -1);
        Deque<Integer> st = new ArrayDeque<>();   // values to the right of i, strictly decreasing bottom to top
        for (int i = n - 1; i >= 0; i--) {
            while (!st.isEmpty() && st.peek() <= a[i]) st.pop();
            if (!st.isEmpty()) res[i] = st.peek();
            st.push(a[i]);
        }
        return res;
    }

    // Formats like [1,2,3] (no spaces) to match the expected strings
    static String show(int[] v) {
        StringBuilder s = new StringBuilder("[");
        for (int i = 0; i < v.length; i++) s.append(i > 0 ? "," : "").append(v[i]);
        return s.append("]").toString();
    }

    public static void main(String[] args) {
        System.out.println("[4,5,2,25]:  expected [5,25,25,-1] vs got " + show(nextGreater(new int[]{4, 5, 2, 25})));
        System.out.println("[13,7,6,12]: expected [-1,12,12,-1] vs got " + show(nextGreater(new int[]{13, 7, 6, 12})));
    }
}
