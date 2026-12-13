// #243 Rotten Oranges (Graph BFS variation)
// Approach: Multi-source BFS. Enqueue all rotten cells at minute 0, count fresh ones, then
//           expand level by level (one level = one minute) rotting 4-neighbours.
// Time    : O(m * n)
// Space   : O(m * n) for the queue
#include <bits/stdc++.h>
using namespace std;

int orangesRotting(vector<vector<int>> grid) {
    int m = (int)grid.size(), n = (int)grid[0].size(), fresh = 0;
    queue<pair<int, int>> q;
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++) {
            if (grid[r][c] == 2) q.push({r, c});      // every rotten orange is a source
            else if (grid[r][c] == 1) fresh++;
        }

    const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    int minutes = 0;
    while (!q.empty() && fresh > 0) {                 // stop once nothing is fresh
        for (int s = (int)q.size(); s > 0; s--) {     // one BFS level = one minute
            auto [r, c] = q.front();
            q.pop();
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= m || nc < 0 || nc >= n || grid[nr][nc] != 1) continue;
                grid[nr][nc] = 2;                     // rot it (also acts as visited)
                fresh--;
                q.push({nr, nc});
            }
        }
        minutes++;
    }
    return fresh == 0 ? minutes : -1;
}

int main() {
    cout << "expected 4  vs got " << orangesRotting({{2, 1, 1}, {1, 1, 0}, {0, 1, 1}}) << "\n";
    cout << "expected -1 vs got " << orangesRotting({{2, 1, 1}, {0, 1, 1}, {1, 0, 1}}) << "\n";
    cout << "expected 0  vs got " << orangesRotting({{0, 2}}) << "\n";
    return 0;
}
