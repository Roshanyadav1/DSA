// #118 Rat in a maze
// Approach: DFS + backtracking from (0,0); try moves in "DLRU" order so paths come out sorted;
//           mark a cell visited while it is on the current path, unmark when returning.
// Time: O(3^(n^2)) worst case   Space: O(n^2) visited + recursion
#include <bits/stdc++.h>
using namespace std;

const string DIRS = "DLRU";
const int DR[] = {1, 0, 0, -1};
const int DC[] = {0, -1, 1, 0};

void dfs(int r, int c, const vector<vector<int>>& maze, vector<vector<bool>>& vis, string& path,
         vector<string>& out) {
    int n = maze.size();
    if (r == n - 1 && c == n - 1) {        // reached destination
        out.push_back(path);
        return;
    }
    vis[r][c] = true;                       // on the current path
    for (int d = 0; d < 4; d++) {
        int nr = r + DR[d], nc = c + DC[d];
        if (nr < 0 || nc < 0 || nr >= n || nc >= n) continue;
        if (maze[nr][nc] == 0 || vis[nr][nc]) continue;
        path.push_back(DIRS[d]);
        dfs(nr, nc, maze, vis, path, out);
        path.pop_back();
    }
    vis[r][c] = false;                      // backtrack: free the cell for other paths
}

vector<string> findPaths(const vector<vector<int>>& maze) {
    int n = maze.size();
    vector<string> out;
    if (maze[0][0] == 0 || maze[n - 1][n - 1] == 0) return out;
    vector<vector<bool>> vis(n, vector<bool>(n, false));
    string path;
    dfs(0, 0, maze, vis, path, out);
    return out;
}

string join(const vector<string>& v) {
    if (v.empty()) return "(none)";
    string r;
    for (size_t i = 0; i < v.size(); i++) r += (i ? " " : "") + v[i];
    return r;
}

int main() {
    vector<vector<int>> m1 = {{1, 0, 0, 0}, {1, 1, 0, 1}, {1, 1, 0, 0}, {0, 1, 1, 1}};
    vector<vector<int>> m2 = {{1, 0}, {1, 0}};
    cout << "maze 1: expected DDRDRR DRDDRR vs got " << join(findPaths(m1)) << "\n";
    cout << "maze 2: expected (none) vs got " << join(findPaths(m2)) << "\n";
    return 0;
}
