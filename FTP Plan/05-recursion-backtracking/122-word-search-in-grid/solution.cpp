// #122 Word search in grid
// Approach: DFS + backtracking from every cell; mark the cell '#' while on the path, restore after.
// Time: O(m * n * 3^L)   Space: O(L) recursion depth
#include <bits/stdc++.h>
using namespace std;

bool dfs(vector<vector<char>>& b, const string& w, int r, int c, int k) {
    if (r < 0 || c < 0 || r >= (int)b.size() || c >= (int)b[0].size()) return false;
    if (b[r][c] != w[k]) return false;          // mismatch, or '#' = already on the path
    if (k == (int)w.size() - 1) return true;    // matched the last letter
    char saved = b[r][c];
    b[r][c] = '#';                              // choose
    bool found = dfs(b, w, r + 1, c, k + 1) || dfs(b, w, r - 1, c, k + 1) ||
                 dfs(b, w, r, c + 1, k + 1) || dfs(b, w, r, c - 1, k + 1);
    b[r][c] = saved;                            // un-choose: restore the letter
    return found;
}

bool exist(vector<vector<char>> b, const string& w) {
    if (w.size() > b.size() * b[0].size()) return false;
    for (int r = 0; r < (int)b.size(); r++)
        for (int c = 0; c < (int)b[0].size(); c++)
            if (dfs(b, w, r, c, 0)) return true;
    return false;
}

int main() {
    vector<vector<char>> board = {{'A', 'B', 'C', 'E'}, {'S', 'F', 'C', 'S'}, {'A', 'D', 'E', 'E'}};
    vector<pair<string, bool>> tests = {{"ABCCED", true}, {"SEE", true}, {"ABCB", false}};
    cout << boolalpha;
    for (auto& [w, expected] : tests)
        cout << w << ": expected " << expected << " vs got " << exist(board, w) << "\n";
    return 0;
}
