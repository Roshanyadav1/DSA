// #120 Sudoku solver
// Approach: backtracking over the empty cells; 9-bit masks per row/column/box give the legal digits
//           of a cell in O(1). Returns true on the first full solution.
// Time: O(9^m) worst case, m = empty cells (fast in practice)   Space: O(m) recursion
import java.util.ArrayList;
import java.util.List;

public class Solution {
    static class SudokuSolver {
        int[] rows = new int[9], cols = new int[9], boxes = new int[9];   // bit d set => digit d+1 used
        List<int[]> empties = new ArrayList<>();

        static int boxId(int r, int c) { return (r / 3) * 3 + c / 3; }

        void toggle(int r, int c, int d) {              // XOR sets or clears the same bit
            rows[r] ^= 1 << d;
            cols[c] ^= 1 << d;
            boxes[boxId(r, c)] ^= 1 << d;
        }

        boolean solve(char[][] b, int k) {
            if (k == empties.size()) return true;       // every empty cell filled
            int r = empties.get(k)[0], c = empties.get(k)[1];
            int used = rows[r] | cols[c] | boxes[boxId(r, c)];
            for (int d = 0; d < 9; d++) {
                if ((used & (1 << d)) != 0) continue;  // digit already in row/col/box
                b[r][c] = (char) ('1' + d);
                toggle(r, c, d);
                if (solve(b, k + 1)) return true;
                toggle(r, c, d);                        // undo and try the next digit
                b[r][c] = '.';
            }
            return false;                               // dead end: caller must backtrack
        }

        boolean solveSudoku(char[][] b) {
            for (int r = 0; r < 9; r++)
                for (int c = 0; c < 9; c++) {
                    if (b[r][c] == '.') empties.add(new int[]{r, c});
                    else toggle(r, c, b[r][c] - '1');
                }
            return solve(b, 0);
        }
    }

    public static void main(String[] args) {
        String[] puzzle = {"53..7....", "6..195...", ".98....6.", "8...6...3", "4..8.3..1",
                           "7...2...6", ".6....28.", "...419..5", "....8..79"};
        String[] expected = {"534678912", "672195348", "198342567", "859761423", "426853791",
                             "713924856", "961537284", "287419635", "345286179"};
        char[][] board = new char[9][];
        for (int i = 0; i < 9; i++) board[i] = puzzle[i].toCharArray();

        SudokuSolver solver = new SudokuSolver();
        boolean ok = solver.solveSudoku(board);
        boolean match = ok;
        for (int r = 0; r < 9; r++) {
            String got = new String(board[r]);
            System.out.println("expected " + expected[r] + " vs got " + got);
            if (!got.equals(expected[r])) match = false;
        }
        System.out.println(match ? "Solved correctly" : "Mismatch!");
    }
}
