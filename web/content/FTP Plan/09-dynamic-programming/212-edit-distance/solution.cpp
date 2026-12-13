// #212 Edit Distance
// Approach: dp[i][j] = min edits a[0..i-1] -> b[0..j-1].
//   equal -> dp[i-1][j-1]; else 1 + min(replace dp[i-1][j-1], delete dp[i-1][j], insert dp[i][j-1]).
//   dp[i][0] = i, dp[0][j] = j. Memoization + tabulation.
// Time: O(n * m)   Space: O(n * m)
#include <bits/stdc++.h>
using namespace std;

int editMemo(int i, int j, const string& a, const string& b, vector<vector<int>>& memo) {
    if (i == 0) return j;                                     // insert remaining j chars
    if (j == 0) return i;                                     // delete remaining i chars
    int& res = memo[i][j];
    if (res != -1) return res;
    if (a[i - 1] == b[j - 1]) return res = editMemo(i - 1, j - 1, a, b, memo);
    return res = 1 + min({editMemo(i - 1, j - 1, a, b, memo),   // replace
                          editMemo(i - 1, j, a, b, memo),       // delete
                          editMemo(i, j - 1, a, b, memo)});     // insert
}

int editTab(const string& a, const string& b) {
    int n = a.size(), m = b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1));
    for (int i = 0; i <= n; i++) dp[i][0] = i;
    for (int j = 0; j <= m; j++) dp[0][j] = j;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            dp[i][j] = (a[i - 1] == b[j - 1])
                           ? dp[i - 1][j - 1]
                           : 1 + min({dp[i - 1][j - 1], dp[i - 1][j], dp[i][j - 1]});
    return dp[n][m];
}

int main() {
    struct T { string a, b; int expected; };
    vector<T> tests = {{"horse", "ros", 3}, {"intention", "execution", 5}, {"", "abc", 3}, {"same", "same", 0}};
    for (auto& t : tests) {
        vector<vector<int>> memo(t.a.size() + 1, vector<int>(t.b.size() + 1, -1));
        cout << "\"" << t.a << "\" -> \"" << t.b << "\"  expected " << t.expected
             << " vs got memo=" << editMemo(t.a.size(), t.b.size(), t.a, t.b, memo)
             << " tab=" << editTab(t.a, t.b) << "\n";
    }
    return 0;
}
