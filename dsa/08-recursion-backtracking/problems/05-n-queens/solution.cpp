// Problem: N-Queens (LeetCode 51)
// Approach: Backtracking row by row; columns and both diagonals tracked in boolean arrays
//           so each safety check is O(1).  "\" diagonal id = r - c + n - 1,  "/" id = r + c.
// Time: O(n!) upper bound (+ O(n^2) per solution copy)   Space: O(n^2) board
#include <bits/stdc++.h>
using namespace std;

class Solution {
    int n;
    vector<vector<string>> result;
    vector<string> board;
    vector<bool> col, diag1, diag2;   // occupied column / "\" diagonal / "/" diagonal

    void solve(int r) {
        if (r == n) {                         // base case: a queen in every row
            result.push_back(board);
            return;
        }
        for (int c = 0; c < n; c++) {
            if (col[c] || diag1[r - c + n - 1] || diag2[r + c]) continue;   // attacked -> prune
            board[r][c] = 'Q';                                             // choose
            col[c] = diag1[r - c + n - 1] = diag2[r + c] = true;
            solve(r + 1);                                                  // explore next row
            board[r][c] = '.';                                             // un-choose
            col[c] = diag1[r - c + n - 1] = diag2[r + c] = false;
        }
    }

public:
    vector<vector<string>> solveNQueens(int size) {
        n = size;
        result.clear();
        board.assign(n, string(n, '.'));
        col.assign(n, false);
        diag1.assign(2 * n - 1, false);
        diag2.assign(2 * n - 1, false);
        solve(0);
        return result;
    }
};

int main() {
    Solution sol;
    for (int n : {4, 1, 3}) {
        auto res = sol.solveNQueens(n);
        cout << "n = " << n << ": " << res.size() << " solution(s)\n";  // expected 2, 1, 0
        for (auto& b : res) {
            for (auto& row : b) cout << "  " << row << "\n";
            cout << "\n";
        }
    }
    cout << "n = 8: " << sol.solveNQueens(8).size() << " solutions\n";  // expected 92
    return 0;
}
