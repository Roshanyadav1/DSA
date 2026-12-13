// #237 Josephus Problem
// Approach: Recurrence J(1) = 0, J(m) = (J(m-1) + k) % m (0-indexed survivor). After one person
//           leaves, the problem is the same with m-1 people relabelled k places ahead.
//           A queue simulation is included to verify the formula.
// Time    : O(n) (formula), O(n*k) (simulation)
// Space   : O(1) (formula)
import java.util.ArrayDeque;
import java.util.Queue;

public class Solution {
    static int josephus(int n, int k) {
        int res = 0;                                        // survivor index when 1 person remains
        for (int m = 2; m <= n; m++) res = (res + k) % m;   // grow the circle back to n
        return res + 1;                                     // convert to 1-indexed
    }

    static int simulate(int n, int k) {
        Queue<Integer> q = new ArrayDeque<>();
        for (int i = 1; i <= n; i++) q.add(i);
        while (q.size() > 1) {
            for (int i = 0; i < k - 1; i++) q.add(q.poll());   // skip k-1 people
            q.poll();                                          // eliminate k-th
        }
        return q.peek();
    }

    public static void main(String[] args) {
        System.out.println("n=5, k=2: expected 3 vs got " + josephus(5, 2));
        System.out.println("n=6, k=5: expected 1 vs got " + josephus(6, 5));
        System.out.println("n=7, k=3: expected " + simulate(7, 3) + " (simulation) vs got " + josephus(7, 3));
    }
}
