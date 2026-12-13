// #181 Number of islands
// Approach: scan the grid; each unvisited '1' starts a new island, then DFS sinks the whole island.
// Time: O(m*n)   Space: O(m*n) recursion in the worst case
#include <bits/stdc++.h>
using namespace std;

void sink(vector<vector<char>>& g, int r, int c) {
    if (r < 0 || c < 0 || r >= (int)g.size() || c >= (int)g[0].size() || g[r][c] != '1') return;
    g[r][c] = '0';                    // mark visited by turning land into water
    sink(g, r + 1, c); sink(g, r - 1, c);
    sink(g, r, c + 1); sink(g, r, c - 1);
}

int numIslands(vector<vector<char>> grid) {   // by value: caller's grid is untouched
    int count = 0;
    for (int r = 0; r < (int)grid.size(); r++)
        for (int c = 0; c < (int)grid[0].size(); c++)
            if (grid[r][c] == '1') { count++; sink(grid, r, c); }
    return count;
}

int main() {
    vector<vector<char>> g1 = {
        {'1', '1', '0', '0', '0'},
        {'1', '1', '0', '0', '0'},
        {'0', '0', '1', '0', '0'},
        {'0', '0', '0', '1', '1'}};
    vector<vector<char>> g2 = {
        {'1', '1', '1', '1', '0'},
        {'1', '1', '0', '1', '0'},
        {'1', '1', '0', '0', '0'},
        {'0', '0', '0', '0', '0'}};
    cout << "expected 3 vs got " << numIslands(g1) << "\n";
    cout << "expected 1 vs got " << numIslands(g2) << "\n";
    return 0;
}
