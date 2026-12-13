// #109 Maximum of minimum for every window size
// Approach: for every a[i], find the largest window in which it is the minimum using
//           previous-smaller (L) and next-smaller (R) indices: len = R - L - 1.
//           ans[len] = max(ans[len], a[i]). An element that is min of a window of size len is
//           also >= min of some window of every smaller size, so finally
//           ans[k] = max(ans[k], ans[k+1]) from right to left.
// Time    : O(n) - two monotonic-stack passes + one fill pass
// Space   : O(n)
import java.util.ArrayDeque;
import java.util.Arrays;
import java.util.Deque;

public class Solution {
    static int[] maxOfMin(int[] a) {
        int n = a.length;
        int[] L = new int[n];
        int[] R = new int[n];
        Arrays.fill(L, -1);
        Arrays.fill(R, n);
        Deque<Integer> st = new ArrayDeque<>();
        for (int i = 0; i < n; i++) {                       // previous strictly smaller
            while (!st.isEmpty() && a[st.peek()] >= a[i]) st.pop();
            if (!st.isEmpty()) L[i] = st.peek();
            st.push(i);
        }
        st.clear();
        for (int i = n - 1; i >= 0; i--) {                  // next strictly smaller
            while (!st.isEmpty() && a[st.peek()] >= a[i]) st.pop();
            if (!st.isEmpty()) R[i] = st.peek();
            st.push(i);
        }
        int[] ans = new int[n + 2];                         // ans[len], 1-indexed
        Arrays.fill(ans, Integer.MIN_VALUE);
        for (int i = 0; i < n; i++) {
            int len = R[i] - L[i] - 1;
            ans[len] = Math.max(ans[len], a[i]);
        }
        for (int len = n - 1; len >= 1; len--) ans[len] = Math.max(ans[len], ans[len + 1]);
        return Arrays.copyOfRange(ans, 1, n + 1);
    }

    static String show(int[] v) {
        StringBuilder s = new StringBuilder("[");
        for (int i = 0; i < v.length; i++) s.append(i > 0 ? "," : "").append(v[i]);
        return s.append("]").toString();
    }

    public static void main(String[] args) {
        System.out.println("expected [70,30,20,10,10,10,10] vs got "
                + show(maxOfMin(new int[]{10, 20, 30, 50, 10, 70, 30})));
        System.out.println("expected [3,2,1] vs got " + show(maxOfMin(new int[]{1, 2, 3})));
    }
}
