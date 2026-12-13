// #119 N-Queens problem
// Approach: backtrack row by row; columns and both diagonals tracked in boolean arrays (O(1) check).
//           "\" diagonal id = r - c + n - 1, "/" diagonal id = r + c.
// Time: O(n!) upper bound   Space: O(n^2) board + O(n) arrays/recursion
#include <bits/stdc++.h>
using namespace std;

class NQueens {
    int n = 0;
    vector<string> board;
    vector<bool> col, d1, d2;
    vector<vector<string>> res;

    void solve(int r) {
        if (r == n) {                                   // every row has a queen
            res.push_back(board);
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

public:
    vector<vector<string>> solveNQueens(int size) {
        n = size;
        board.assign(n, string(n, '.'));
        col.assign(n, false);
        d1.assign(2 * n - 1, false);
        d2.assign(2 * n - 1, false);
        res.clear();
        solve(0);
        return res;
    }
};

int main() {
    NQueens q;
    auto sols = q.solveNQueens(4);
    cout << "n = 4: expected 2 vs got " << sols.size() << " solutions\n";
    for (auto& b : sols) {
        for (auto& row : b) cout << "  " << row << "\n";
        cout << "\n";
    }
    vector<pair<int, int>> counts = {{1, 1}, {3, 0}, {8, 92}};
    for (auto [n, expected] : counts)
        cout << "n = " << n << ": expected " << expected << " vs got " << q.solveNQueens(n).size() << "\n";
    return 0;
}
