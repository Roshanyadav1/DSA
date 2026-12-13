// Problem: Word Search (LeetCode 79)
// Approach: DFS + backtracking from every cell. Mark the cell with '#' while it is on the
//           current path (choose), try 4 neighbours (explore), then restore it (un-choose).
// Time: O(m * n * 3^L)   Space: O(L) recursion depth (L = word length)
#include <bits/stdc++.h>
using namespace std;

class Solution {
    int m, n;

    bool dfs(vector<vector<char>>& board, const string& word, int r, int c, int k) {
        if (r < 0 || r >= m || c < 0 || c >= n) return false;   // off the grid
        if (board[r][c] != word[k]) return false;               // mismatch or already visited ('#')
        if (k == (int)word.size() - 1) return true;             // matched the last letter

        char saved = board[r][c];
        board[r][c] = '#';                                      // choose: mark visited
        bool found = dfs(board, word, r + 1, c, k + 1) ||       // explore 4 directions
                     dfs(board, word, r - 1, c, k + 1) ||       // (|| stops at first success)
                     dfs(board, word, r, c + 1, k + 1) ||
                     dfs(board, word, r, c - 1, k + 1);
        board[r][c] = saved;                                    // un-choose: restore cell
        return found;
    }

public:
    bool exist(vector<vector<char>>& board, const string& word) {
        m = board.size();
        n = board[0].size();
        if ((int)word.size() > m * n) return false;             // cannot fit without reuse
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++)
                if (dfs(board, word, r, c, 0)) return true;
        return false;
    }
};

int main() {
    Solution sol;
    vector<vector<char>> board = {
        {'A', 'B', 'C', 'E'},
        {'S', 'F', 'C', 'S'},
        {'A', 'D', 'E', 'E'}};
    cout << boolalpha;
    cout << sol.exist(board, "ABCCED") << "\n";   // expected true
    cout << sol.exist(board, "SEE") << "\n";      // expected true
    cout << sol.exist(board, "ABCB") << "\n";     // expected false
    return 0;
}
