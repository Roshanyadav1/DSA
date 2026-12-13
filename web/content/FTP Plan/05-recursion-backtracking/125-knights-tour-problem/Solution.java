// #125 Knight's tour problem
// Approach: backtracking where the next moves are tried in Warnsdorff order (fewest onward moves first).
//           The heuristic almost always succeeds on the first branch; backtracking keeps it correct.
// Time: O(8^(n^2)) worst case, ~O(n^2) in practice   Space: O(n^2)
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Solution {
    static final int[] DR = {2, 1, -1, -2, -2, -1, 1, 2};
    static final int[] DC = {1, 2, 2, 1, -1, -2, -2, -1};

    static class KnightsTour {
        int n;
        int[][] board;   // step number, -1 = unvisited

        boolean isFree(int r, int c) { return r >= 0 && c >= 0 && r < n && c < n && board[r][c] == -1; }

        int degree(int r, int c) {             // onward moves available from (r, c)
            int d = 0;
            for (int k = 0; k < 8; k++) if (isFree(r + DR[k], c + DC[k])) d++;
            return d;
        }

        boolean solve(int r, int c, int step) {
            if (step == n * n) return true;    // every cell visited
            List<int[]> next = new ArrayList<>();   // {degree, r, c}
            for (int k = 0; k < 8; k++) {
                int nr = r + DR[k], nc = c + DC[k];
                if (isFree(nr, nc)) next.add(new int[]{degree(nr, nc), nr, nc});
            }
            // Warnsdorff: hardest-to-reach squares first (List.sort is stable, like stable_sort)
            next.sort((x, y) -> Integer.compare(x[0], y[0]));
            for (int[] m : next) {
                board[m[1]][m[2]] = step;
                if (solve(m[1], m[2], step + 1)) return true;
                board[m[1]][m[2]] = -1;        // backtrack
            }
            return false;
        }

        boolean tour(int size, int[][][] out) {
            n = size;
            board = new int[n][n];
            for (int[] row : board) Arrays.fill(row, -1);
            board[0][0] = 0;
            boolean ok = solve(0, 0, 1);
            out[0] = board;
            return ok;
        }
    }

    // independent check: every step 0..n^2-1 appears once and consecutive steps are a knight move apart
    static boolean validTour(int[][] b) {
        int n = b.length;
        int[][] pos = new int[n * n][];
        for (int r = 0; r < n; r++)
            for (int c = 0; c < n; c++) {
                if (b[r][c] < 0 || pos[b[r][c]] != null) return false;
                pos[b[r][c]] = new int[]{r, c};
            }
        for (int s = 1; s < n * n; s++) {
            int dr = Math.abs(pos[s][0] - pos[s - 1][0]), dc = Math.abs(pos[s][1] - pos[s - 1][1]);
            if (!((dr == 1 && dc == 2) || (dr == 2 && dc == 1))) return false;
        }
        return true;
    }

    public static void main(String[] args) {
        KnightsTour kt = new KnightsTour();
        int[][][] holder = new int[1][][];
        boolean ok = kt.tour(5, holder);
        int[][] b = holder[0];
        System.out.println("n = 5: expected tour found = 1 vs got " + (ok ? 1 : 0));
        for (int[] row : b) {
            StringBuilder sb = new StringBuilder();
            for (int x : row) sb.append(String.format("%3d", x));
            System.out.println(sb);
        }
        System.out.println("valid tour: expected 1 vs got " + (validTour(b) ? 1 : 0));
        System.out.println("n = 3: expected tour found = 0 vs got " + (kt.tour(3, holder) ? 1 : 0));
    }
}
