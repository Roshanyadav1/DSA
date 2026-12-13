// #37 Sparse table for RMQ
// Approach: st[j][i] = min of arr[i .. i + 2^j - 1], built from two halves of length 2^(j-1).
//           Query [l, r] = min of two overlapping power-of-two blocks (min is idempotent).
// Time: O(n log n) build, O(1) per query   Space: O(n log n)
public class Solution {
    static class SparseTable {
        private final int[][] st;
        private final int[] lg;   // lg[x] = floor(log2(x))

        SparseTable(int[] arr) {
            int n = arr.length;
            lg = new int[n + 1];
            for (int x = 2; x <= n; x++) lg[x] = lg[x / 2] + 1;
            int log = lg[n] + 1;
            st = new int[log][n];
            st[0] = arr.clone();                                      // blocks of length 1
            for (int j = 1; j < log; j++)
                for (int i = 0; i + (1 << j) <= n; i++)
                    st[j][i] = Math.min(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]); // left half, right half
        }

        int query(int l, int r) {
            int k = lg[r - l + 1];                                    // largest power of two <= length
            return Math.min(st[k][l], st[k][r - (1 << k) + 1]);       // block from l, block ending at r
        }
    }

    public static void main(String[] args) {
        SparseTable table = new SparseTable(new int[]{7, 2, 3, 0, 5, 10, 3, 12, 18});
        int[][] queries = {{0, 4, 0}, {4, 7, 3}, {7, 8, 12}, {5, 5, 10}, {0, 8, 0}};   // l, r, expected
        for (int[] q : queries)
            System.out.println("min(" + q[0] + ", " + q[1] + "): expected " + q[2] + " vs got " + table.query(q[0], q[1]));
    }
}
