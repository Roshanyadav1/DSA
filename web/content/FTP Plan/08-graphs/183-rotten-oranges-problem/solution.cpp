// #183 Rotten oranges problem
// Approach: multi-source BFS from all rotten oranges; each BFS level is one minute.
// Time: O(m*n)   Space: O(m*n)
#include <bits/stdc++.h>
using namespace std;

int orangesRotting(vector<vector<int>> grid) {
    int m = grid.size(), n = grid[0].size(), fresh = 0, minutes = 0;
    queue<pair<int, int>> q;
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++) {
            if (grid[r][c] == 2) q.push({r, c});   // every rotten orange is a source
            else if (grid[r][c] == 1) fresh++;
        }
    int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    while (!q.empty() && fresh > 0) {              // stop as soon as nothing is fresh
        int sz = q.size();
        for (int i = 0; i < sz; i++) {             // process exactly one minute
            auto [r, c] = q.front(); q.pop();
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nc < 0 || nr >= m || nc >= n || grid[nr][nc] != 1) continue;
                grid[nr][nc] = 2;
                fresh--;
                q.push({nr, nc});
            }
        }
        minutes++;
    }
    return fresh == 0 ? minutes : -1;
}

int main() {
    cout << "expected 4 vs got " << orangesRotting({{2, 1, 1}, {1, 1, 0}, {0, 1, 1}}) << "\n";
    cout << "expected -1 vs got " << orangesRotting({{2, 1, 1}, {0, 1, 1}, {1, 0, 1}}) << "\n";
    cout << "expected 0 vs got " << orangesRotting({{0, 2}}) << "\n";
    return 0;
}
