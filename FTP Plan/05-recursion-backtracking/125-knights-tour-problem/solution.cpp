// #125 Knight's tour problem
// Approach: backtracking where the next moves are tried in Warnsdorff order (fewest onward moves first).
//           The heuristic almost always succeeds on the first branch; backtracking keeps it correct.
// Time: O(8^(n^2)) worst case, ~O(n^2) in practice   Space: O(n^2)
#include <bits/stdc++.h>
using namespace std;

const int DR[8] = {2, 1, -1, -2, -2, -1, 1, 2};
const int DC[8] = {1, 2, 2, 1, -1, -2, -2, -1};

class KnightsTour {
    int n = 0;
    vector<vector<int>> board;   // step number, -1 = unvisited

    bool isFree(int r, int c) const { return r >= 0 && c >= 0 && r < n && c < n && board[r][c] == -1; }

    int degree(int r, int c) const {           // onward moves available from (r, c)
        int d = 0;
        for (int k = 0; k < 8; k++) d += isFree(r + DR[k], c + DC[k]);
        return d;
    }

    bool solve(int r, int c, int step) {
        if (step == n * n) return true;        // every cell visited
        vector<array<int, 3>> next;            // {degree, r, c}
        for (int k = 0; k < 8; k++) {
            int nr = r + DR[k], nc = c + DC[k];
            if (isFree(nr, nc)) next.push_back({degree(nr, nc), nr, nc});
        }
        stable_sort(next.begin(), next.end(),  // Warnsdorff: hardest-to-reach squares first
                    [](const array<int, 3>& a, const array<int, 3>& b) { return a[0] < b[0]; });
        for (auto& [d, nr, nc] : next) {
            board[nr][nc] = step;
            if (solve(nr, nc, step + 1)) return true;
            board[nr][nc] = -1;                // backtrack
        }
        return false;
    }

public:
    bool tour(int size, vector<vector<int>>& out) {
        n = size;
        board.assign(n, vector<int>(n, -1));
        board[0][0] = 0;
        bool ok = solve(0, 0, 1);
        out = board;
        return ok;
    }
};

// independent check: every step 0..n^2-1 appears once and consecutive steps are a knight move apart
bool validTour(const vector<vector<int>>& b) {
    int n = b.size();
    vector<pair<int, int>> pos(n * n, {-1, -1});
    for (int r = 0; r < n; r++)
        for (int c = 0; c < n; c++) {
            if (b[r][c] < 0 || pos[b[r][c]].first != -1) return false;
            pos[b[r][c]] = {r, c};
        }
    for (int s = 1; s < n * n; s++) {
        int dr = abs(pos[s].first - pos[s - 1].first), dc = abs(pos[s].second - pos[s - 1].second);
        if (!((dr == 1 && dc == 2) || (dr == 2 && dc == 1))) return false;
    }
    return true;
}

int main() {
    KnightsTour kt;
    vector<vector<int>> b;
    bool ok = kt.tour(5, b);
    cout << "n = 5: expected tour found = 1 vs got " << ok << "\n";
    for (auto& row : b) {
        for (int x : row) cout << setw(3) << x;
        cout << "\n";
    }
    cout << "valid tour: expected 1 vs got " << validTour(b) << "\n";
    cout << "n = 3: expected tour found = 0 vs got " << kt.tour(3, b) << "\n";
    return 0;
}
