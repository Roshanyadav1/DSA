/*
 * Problem : 0/1 Knapsack (GFG)
 * Approach: Take-or-skip DP.
 *           dp[i][w] = max value from first i items with capacity w
 *                    = max(dp[i-1][w], val[i-1] + dp[i-1][w - wt[i-1]])
 *           Versions: memoization, 2D tabulation, 1D (capacity loop runs DOWNWARD).
 * Time    : O(n * W)
 * Space   : O(n * W) memo / 2D, O(W) for 1D
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // ---------- Memoization (top-down) ----------
    int knapsackMemo(int W, vector<int>& wt, vector<int>& val) {
        int n = wt.size();
        vector<vector<int>> memo(n, vector<int>(W + 1, -1));
        return helper(0, W, wt, val, memo);
    }

    // ---------- Tabulation (2D) ----------
    int knapsackTab(int W, vector<int>& wt, vector<int>& val) {
        int n = wt.size();
        vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0)); // row 0 = no items
        for (int i = 1; i <= n; i++) {
            for (int w = 0; w <= W; w++) {
                dp[i][w] = dp[i - 1][w];                        // skip item i-1
                if (wt[i - 1] <= w)                             // take item i-1 if it fits
                    dp[i][w] = max(dp[i][w], val[i - 1] + dp[i - 1][w - wt[i - 1]]);
            }
        }
        return dp[n][W];
    }

    // ---------- Space-optimised 1D (submit this) ----------
    int knapSack(int W, vector<int>& wt, vector<int>& val) {
        vector<int> dp(W + 1, 0);                               // dp[w] = best with capacity w
        for (size_t i = 0; i < wt.size(); i++)
            for (int w = W; w >= wt[i]; w--)                    // DOWNWARD: each item used once
                dp[w] = max(dp[w], val[i] + dp[w - wt[i]]);
        return dp[W];
    }

private:
    // best value deciding items i..n-1 with remaining capacity w
    int helper(int i, int w, vector<int>& wt, vector<int>& val, vector<vector<int>>& memo) {
        if (i == (int)wt.size() || w == 0) return 0;            // no items or no room
        if (memo[i][w] != -1) return memo[i][w];
        int skip = helper(i + 1, w, wt, val, memo);
        int take = 0;
        if (wt[i] <= w) take = val[i] + helper(i + 1, w - wt[i], wt, val, memo);
        return memo[i][w] = max(skip, take);
    }
};

int main() {
    Solution s;
    struct Test { vector<int> wt, val; int W, expected; };
    vector<Test> tests = {
        {{1, 3, 4}, {15, 20, 30}, 4, 35},
        {{4, 5, 1}, {1, 2, 3}, 4, 3},
        {{4, 5, 6}, {1, 2, 3}, 3, 0},
        {{3, 2, 2}, {5, 3, 3}, 4, 6},          // greedy-by-ratio would give 5
    };
    for (auto& t : tests) {
        cout << "W = " << t.W << ", wt = [";
        for (size_t i = 0; i < t.wt.size(); i++) cout << t.wt[i] << (i + 1 < t.wt.size() ? ", " : "");
        cout << "], val = [";
        for (size_t i = 0; i < t.val.size(); i++) cout << t.val[i] << (i + 1 < t.val.size() ? ", " : "");
        cout << "] | memo: " << s.knapsackMemo(t.W, t.wt, t.val)
             << " | 2D: " << s.knapsackTab(t.W, t.wt, t.val)
             << " | 1D: " << s.knapSack(t.W, t.wt, t.val)
             << " | expected: " << t.expected << "\n";
    }
    return 0;
}
