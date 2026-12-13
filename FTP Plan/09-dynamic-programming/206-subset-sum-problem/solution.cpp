// #206 Subset Sum Problem
// Approach: boolean 0/1 knapsack.
//   dp[i][s] = dp[i-1][s] || dp[i-1][s - arr[i-1]], dp[i][0] = true.
//   Memoization + 2D tabulation + 1D tabulation (sum loop descending).
// Time: O(n * sum)   Space: O(n * sum) 2D, O(sum) 1D
#include <bits/stdc++.h>
using namespace std;

// memo values: -1 unknown, 0 false, 1 true
bool subsetMemo(int i, int s, const vector<int>& a, vector<vector<int>>& memo) {
    if (s == 0) return true;                                  // empty subset completes it
    if (i == (int)a.size()) return false;                     // no elements left
    int& res = memo[i][s];
    if (res != -1) return res;
    bool ok = subsetMemo(i + 1, s, a, memo);                  // skip a[i]
    if (!ok && a[i] <= s) ok = subsetMemo(i + 1, s - a[i], a, memo); // take a[i]
    res = ok;
    return ok;
}

bool subset2D(const vector<int>& a, int sum) {
    int n = a.size();
    vector<vector<bool>> dp(n + 1, vector<bool>(sum + 1, false));
    for (int i = 0; i <= n; i++) dp[i][0] = true;             // sum 0 always reachable
    for (int i = 1; i <= n; i++)
        for (int s = 1; s <= sum; s++) {
            dp[i][s] = dp[i - 1][s];
            if (a[i - 1] <= s && dp[i - 1][s - a[i - 1]]) dp[i][s] = true;
        }
    return dp[n][sum];
}

bool subset1D(const vector<int>& a, int sum) {
    vector<bool> dp(sum + 1, false);
    dp[0] = true;
    for (int x : a)
        for (int s = sum; s >= x; s--)                        // descending: each element once
            if (dp[s - x]) dp[s] = true;
    return dp[sum];
}

int main() {
    struct T { vector<int> a; int sum; bool expected; };
    vector<T> tests = {
        {{3, 34, 4, 12, 5, 2}, 9, true},
        {{3, 34, 4, 12, 5, 2}, 30, false},
        {{1, 2, 3}, 0, true},
        {{2, 4, 6}, 5, false},
    };
    cout << boolalpha;
    for (auto& t : tests) {
        vector<vector<int>> memo(t.a.size(), vector<int>(t.sum + 1, -1));
        cout << "sum=" << t.sum << "  expected " << t.expected
             << " vs got memo=" << subsetMemo(0, t.sum, t.a, memo)
             << " 2D=" << subset2D(t.a, t.sum)
             << " 1D=" << subset1D(t.a, t.sum) << "\n";
    }
    return 0;
}
