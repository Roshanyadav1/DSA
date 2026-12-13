// #112 Fibonacci sequence
// Approach: recursion + memoization (each F(k) computed once); iterative O(1)-space version too.
// Time: O(n)   Space: O(n) memo + stack
import java.util.Arrays;

public class Solution {
    static long fibMemo(int n, long[] memo) {
        if (n < 2) return n;                    // F(0)=0, F(1)=1
        if (memo[n] != -1) return memo[n];      // already computed
        return memo[n] = fibMemo(n - 1, memo) + fibMemo(n - 2, memo);
    }

    static long fibIter(int n) {
        long a = 0, b = 1;                      // a = F(i), b = F(i+1)
        for (int i = 0; i < n; i++) {
            long c = a + b;
            a = b;
            b = c;
        }
        return a;
    }

    public static void main(String[] args) {
        int n = 7;
        StringBuilder sb = new StringBuilder("First " + (n + 1) + " terms: ");
        for (int i = 0; i <= n; i++) sb.append(fibIter(i)).append(' ');
        System.out.println(sb);

        long[][] tests = {{7, 13}, {0, 0}, {1, 1}, {10, 55}, {50, 12586269025L}};
        for (long[] t : tests) {
            int k = (int) t[0];
            long[] memo = new long[k + 1];
            Arrays.fill(memo, -1);
            System.out.println("F(" + k + "): expected " + t[1] + " vs got " + fibMemo(k, memo)
                    + " (iterative " + fibIter(k) + ")");
        }
    }
}
