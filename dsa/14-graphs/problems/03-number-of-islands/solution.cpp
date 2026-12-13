// Problem : Number of Islands (LeetCode 200)
// Approach: Scan the grid; each unvisited '1' starts a new island, which is then flood-filled
//           ("sunk" to '0') with DFS so its cells aren't counted again. BFS version included.
// Time    : O(m * n)
// Space   : O(m * n) worst case (recursion stack / queue)
#include <bits/stdc++.h>
using namespace std;

class Solution {
    int R = 0, C = 0;

    void sink(vector<vector<char>>& g, int r, int c) {
        if (r < 0 || c < 0 || r >= R || c >= C || g[r][c] != '1') return;  // outside / water / visited
        g[r][c] = '0';                        // mark visited by sinking
        sink(g, r + 1, c);
        sink(g, r - 1, c);
        sink(g, r, c + 1);
        sink(g, r, c - 1);
    }

public:
    int numIslands(vector<vector<char>> grid) {         // by value: keep caller's grid intact
        R = grid.size();
        C = grid[0].size();
        int count = 0;
        for (int r = 0; r < R; r++)
            for (int c = 0; c < C; c++)
                if (grid[r][c] == '1') {    // first cell of an island we haven't seen
                    count++;
                    sink(grid, r, c);
                }
        return count;
    }

    // BFS flood fill: no deep recursion, safe for huge grids
    int numIslandsBFS(vector<vector<char>> grid) {
        int rows = grid.size(), cols = grid[0].size(), count = 0;
        int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        for (int r = 0; r < rows; r++)
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] != '1') continue;
                count++;
                queue<pair<int, int>> q;
                q.push({r, c});
                grid[r][c] = '0';           // mark on push
                while (!q.empty()) {
                    auto [cr, cc] = q.front(); q.pop();
                    for (int d = 0; d < 4; d++) {
                        int nr = cr + dr[d], nc = cc + dc[d];
                        if (nr >= 0 && nc >= 0 && nr < rows && nc < cols && grid[nr][nc] == '1') {
                            grid[nr][nc] = '0';
                            q.push({nr, nc});
                        }
                    }
                }
            }
        return count;
    }
};

int main() {
    Solution sol;
    vector<vector<char>> g1 = {
        {'1', '1', '1', '1', '0'},
        {'1', '1', '0', '1', '0'},
        {'1', '1', '0', '0', '0'},
        {'0', '0', '0', '0', '0'}};
    vector<vector<char>> g2 = {
        {'1', '1', '0', '0', '0'},
        {'1', '1', '0', '0', '0'},
        {'0', '0', '1', '0', '0'},
        {'0', '0', '0', '1', '1'}};
    cout << "Example 1: DFS = " << sol.numIslands(g1) << ", BFS = " << sol.numIslandsBFS(g1) << "\n";  // 1, 1
    cout << "Example 2: DFS = " << sol.numIslands(g2) << ", BFS = " << sol.numIslandsBFS(g2) << "\n";  // 3, 3
    return 0;
}
