// #216 Rod Cutting Problem
// Approach: unbounded knapsack. dp[len] = max over first piece c of price[c-1] + dp[len-c],
//   dp[0] = 0. Memoization + tabulation (also prints the pieces).
// Time: O(n^2)   Space: O(n)
#include <bits/stdc++.h>
using namespace std;

int rodMemo(int len, const vector<int>& price, vector<int>& memo) {
    if (len == 0) return 0;
    if (memo[len] != -1) return memo[len];
    int best = 0;
    for (int c = 1; c <= len; c++)                            // first piece has length c
        best = max(best, price[c - 1] + rodMemo(len - c, price, memo));
    return memo[len] = best;
}

int rodTab(const vector<int>& price, vector<int>& pieces) {
    int n = price.size();
    vector<int> dp(n + 1, 0), firstCut(n + 1, 0);
    for (int len = 1; len <= n; len++)
        for (int c = 1; c <= len; c++)
            if (price[c - 1] + dp[len - c] > dp[len]) {
                dp[len] = price[c - 1] + dp[len - c];
                firstCut[len] = c;                            // remember the best first piece
            }
    for (int len = n; len > 0; len -= firstCut[len]) pieces.push_back(firstCut[len]);
    return dp[n];
}

int main() {
    vector<pair<vector<int>, int>> tests = {
        {{1, 5, 8, 9, 10, 17, 17, 20}, 22}, {{3, 5, 8, 9, 10, 17, 17, 20}, 24}, {{2}, 2}, {{1, 10, 30}, 30},
    };
    for (auto& [price, expected] : tests) {
        vector<int> memo(price.size() + 1, -1), pieces;
        int tab = rodTab(price, pieces);
        cout << "expected " << expected << " vs got memo=" << rodMemo(price.size(), price, memo)
             << " tab=" << tab << "  pieces:";
        for (int p : pieces) cout << " " << p;
        cout << "\n";
    }
    return 0;
}
