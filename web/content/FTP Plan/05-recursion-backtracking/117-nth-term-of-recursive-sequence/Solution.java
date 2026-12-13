// #117 Nth term of recursive sequence
// F(n) = 1 + (2*3) + (4*5*6) + (7*8*9*10) + ... (n groups), mod 1e9+7.
// Approach: recurse over groups carrying (group size i, first number start); next start = start + i.
// Time: O(n^2)   Space: O(n) recursion depth
public class Solution {
    static final long MOD = 1_000_000_007L;

    static long solve(int i, long start, int n) {
        if (i > n) return 0;                            // all n groups summed
        long prod = 1;
        for (long k = start; k < start + i; k++)        // group i holds i consecutive numbers
            prod = prod * (k % MOD) % MOD;              // mod after every multiply
        return (prod + solve(i + 1, start + i, n)) % MOD;
    }

    static long sequence(int n) { return solve(1, 1, n); }

    public static void main(String[] args) {
        long[][] tests = {{5, 365527}, {1, 1}, {3, 127}, {7, 6006997207L % MOD}};
        for (long[] t : tests)
            System.out.println("n = " + t[0] + ": expected " + t[1] + " vs got " + sequence((int) t[0]));
    }
}
