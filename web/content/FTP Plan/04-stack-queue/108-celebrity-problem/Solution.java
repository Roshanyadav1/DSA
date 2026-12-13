// #108 Celebrity problem
// Approach: elimination with a stack. Push everyone; repeatedly pop two people a, b.
//           If a knows b, a is not a celebrity (push b); otherwise b is not (push a).
//           The last person is the only candidate: verify their row is all 0 and column all 1.
// Time    : O(n) knows() calls for elimination + O(n) for verification
// Space   : O(n) for the stack
import java.util.ArrayDeque;
import java.util.Deque;

public class Solution {
    static int celebrity(int[][] M) {
        int n = M.length;
        Deque<Integer> st = new ArrayDeque<>();
        for (int i = 0; i < n; i++) st.push(i);
        while (st.size() > 1) {
            int a = st.pop();
            int b = st.pop();
            st.push(M[a][b] != 0 ? b : a);   // whoever is "known by" or "doesn't know" survives
        }
        int c = st.peek();
        for (int i = 0; i < n; i++) {
            if (i == c) continue;
            if (M[c][i] != 0 || M[i][c] == 0) return -1;   // c knows someone, or someone doesn't know c
        }
        return c;
    }

    public static void main(String[] args) {
        System.out.println("3x3: expected 1 vs got " + celebrity(new int[][]{{0, 1, 0}, {0, 0, 0}, {0, 1, 0}}));
        System.out.println("2x2: expected -1 vs got " + celebrity(new int[][]{{0, 1}, {1, 0}}));
        System.out.println("1x1: expected 0 vs got " + celebrity(new int[][]{{0}}));
    }
}
