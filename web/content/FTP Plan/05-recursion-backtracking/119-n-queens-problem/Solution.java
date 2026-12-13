// #119 N-Queens problem
// Approach: backtrack row by row; columns and both diagonals tracked in boolean arrays (O(1) check).
//           "\" diagonal id = r - c + n - 1, "/" diagonal id = r + c.
// Time: O(n!) upper bound   Space: O(n^2) board + O(n) arrays/recursion
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Solution {
    static class NQueens {
        int n;
        char[][] board;
        boolean[] col, d1, d2;
        List<List<String>> res;

        void solve(int r) {
            if (r == n) {                                   // every row has a queen
                List<String> snap = new ArrayList<>();
                for (char[] row : board) snap.add(new String(row));
                res.add(snap);
                return;
            }
            for (int c = 0; c < n; c++) {
                if (col[c] || d1[r - c + n - 1] || d2[r + c]) continue;   // attacked: prune
                board[r][c] = 'Q';
                col[c] = d1[r - c + n - 1] = d2[r + c] = true;
                solve(r + 1);
                board[r][c] = '.';                                        // backtrack
                col[c] = d1[r - c + n - 1] = d2[r + c] = false;
            }
        }

        List<List<String>> solveNQueens(int size) {
            n = size;
            board = new char[n][n];
            for (char[] row : board) Arrays.fill(row, '.');
            col = new boolean[n];
            d1 = new boolean[2 * n - 1];
            d2 = new boolean[2 * n - 1];
            res = new ArrayList<>();
            solve(0);
            return res;
        }
    }

    public static void main(String[] args) {
        NQueens q = new NQueens();
        List<List<String>> sols = q.solveNQueens(4);
        System.out.println("n = 4: expected 2 vs got " + sols.size() + " solutions");
        for (List<String> b : sols) {
            for (String row : b) System.out.println("  " + row);
            System.out.println();
        }
        int[][] counts = {{1, 1}, {3, 0}, {8, 92}};
        for (int[] c : counts)
            System.out.println("n = " + c[0] + ": expected " + c[1] + " vs got " + q.solveNQueens(c[0]).size());
    }
}
