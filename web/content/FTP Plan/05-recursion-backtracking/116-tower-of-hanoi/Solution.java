// #116 Tower of Hanoi
// Approach: move n-1 disks to helper, move disk n to target, move n-1 disks from helper to target.
// Time: O(2^n) (exactly 2^n - 1 moves)   Space: O(n) recursion depth
public class Solution {
    static long hanoi(int n, char from, char to, char via, boolean print) {
        if (n == 0) return 0;                                   // nothing to move
        long moves = hanoi(n - 1, from, via, to, print);        // clear the way: n-1 disks onto helper
        if (print) System.out.println("  Move disk " + n + " from " + from + " to " + to);
        moves++;
        moves += hanoi(n - 1, via, to, from, print);            // stack n-1 disks back on top of disk n
        return moves;
    }

    public static void main(String[] args) {
        for (int n : new int[]{2, 3}) {
            System.out.println("n = " + n + ":");
            long got = hanoi(n, 'A', 'C', 'B', true);
            System.out.println("  Total moves: expected " + ((1L << n) - 1) + " vs got " + got);
        }
        int n = 10;  // count only, no printing
        System.out.println("n = " + n + ": expected " + ((1L << n) - 1) + " vs got " + hanoi(n, 'A', 'C', 'B', false));
    }
}
