// #120 Sudoku solver
// Approach: backtracking over the empty cells; 9-bit masks per row/column/box give the legal digits
//           of a cell in O(1). Returns true on the first full solution.
// Time: O(9^m) worst case, m = empty cells (fast in practice)   Space: O(m) recursion
#include <bits/stdc++.h>
using namespace std;

class SudokuSolver {
    int rows[9] = {}, cols[9] = {}, boxes[9] = {};     // bit d set => digit d+1 used
    vector<pair<int, int>> empties;

    static int boxId(int r, int c) { return (r / 3) * 3 + c / 3; }

    void toggle(int r, int c, int d) {                  // XOR sets or clears the same bit
        rows[r] ^= 1 << d;
        cols[c] ^= 1 << d;
        boxes[boxId(r, c)] ^= 1 << d;
    }

    bool solve(vector<vector<char>>& b, size_t k) {
        if (k == empties.size()) return true;           // every empty cell filled
        auto [r, c] = empties[k];
        int used = rows[r] | cols[c] | boxes[boxId(r, c)];
        for (int d = 0; d < 9; d++) {
            if (used & (1 << d)) continue;              // digit already in row/col/box
            b[r][c] = char('1' + d);
            toggle(r, c, d);
            if (solve(b, k + 1)) return true;
            toggle(r, c, d);                            // undo and try the next digit
            b[r][c] = '.';
        }
        return false;                                   // dead end: caller must backtrack
    }

public:
    bool solveSudoku(vector<vector<char>>& b) {
        for (int r = 0; r < 9; r++)
            for (int c = 0; c < 9; c++) {
                if (b[r][c] == '.') empties.push_back({r, c});
                else toggle(r, c, b[r][c] - '1');
            }
        return solve(b, 0);
    }
};

int main() {
    vector<string> puzzle = {"53..7....", "6..195...", ".98....6.", "8...6...3", "4..8.3..1",
                             "7...2...6", ".6....28.", "...419..5", "....8..79"};
    vector<string> expected = {"534678912", "672195348", "198342567", "859761423", "426853791",
                               "713924856", "961537284", "287419635", "345286179"};
    vector<vector<char>> board;
    for (auto& s : puzzle) board.push_back(vector<char>(s.begin(), s.end()));

    SudokuSolver solver;
    bool ok = solver.solveSudoku(board);
    bool match = ok;
    for (int r = 0; r < 9; r++) {
        string got(board[r].begin(), board[r].end());
        cout << "expected " << expected[r] << " vs got " << got << "\n";
        if (got != expected[r]) match = false;
    }
    cout << (match ? "Solved correctly\n" : "Mismatch!\n");
    return 0;
}
