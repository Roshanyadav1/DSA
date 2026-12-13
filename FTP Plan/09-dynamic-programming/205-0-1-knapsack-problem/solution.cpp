// #205 0/1 Knapsack Problem
// Approach: take-or-skip DP.
//   dp[i][w] = max(dp[i-1][w], val[i-1] + dp[i-1][w - wt[i-1]]).
//   Memoization, 2D tabulation and 1D tabulation (capacity loop reversed).
// Time: O(n * W)   Space: O(n * W) 2D, O(W) 1D
#include <bits/stdc++.h>
using namespace std;

// f(i, w): best value using items i..n-1 with capacity w
int knapMemo(int i, int w, const vector<int>& wt, const vector<int>& val, vector<vector<int>>& memo) {
    if (i == (int)wt.size() || w == 0) return 0;
    int& res = memo[i][w];
    if (res != -1) return res;
    res = knapMemo(i + 1, w, wt, val, memo);                          // skip item i
    if (wt[i] <= w) res = max(res, val[i] + knapMemo(i + 1, w - wt[i], wt, val, memo)); // take it
    return res;
}

int knap2D(const vector<int>& wt, const vector<int>& val, int W) {
    int n = wt.size();
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));             // row 0 = no items
    for (int i = 1; i <= n; i++)
        for (int w = 0; w <= W; w++) {
            dp[i][w] = dp[i - 1][w];                                   // skip item i-1
            if (wt[i - 1] <= w) dp[i][w] = max(dp[i][w], val[i - 1] + dp[i - 1][w - wt[i - 1]]);
        }
    return dp[n][W];
}

int knap1D(const vector<int>& wt, const vector<int>& val, int W) {
    vector<int> dp(W + 1, 0);
    for (size_t i = 0; i < wt.size(); i++)
        for (int w = W; w >= wt[i]; w--)                               // reverse: dp[w-wt] is still the old row
            dp[w] = max(dp[w], val[i] + dp[w - wt[i]]);
    return dp[W];
}

int main() {
    struct T { vector<int> wt, val; int W, expected; };
    vector<T> tests = {
        {{1, 3, 4, 5}, {1, 4, 5, 7}, 7, 9},
        {{4, 5, 1}, {1, 2, 3}, 4, 3},
        {{5}, {10}, 4, 0},
    };
    for (auto& t : tests) {
        vector<vector<int>> memo(t.wt.size(), vector<int>(t.W + 1, -1));
        cout << "W=" << t.W << "  expected " << t.expected
             << " vs got memo=" << knapMemo(0, t.W, t.wt, t.val, memo)
             << " 2D=" << knap2D(t.wt, t.val, t.W)
             << " 1D=" << knap1D(t.wt, t.val, t.W) << "\n";
    }
    return 0;
}
