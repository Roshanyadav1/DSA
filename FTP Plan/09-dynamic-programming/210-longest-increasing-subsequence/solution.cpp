// #210 Longest Increasing Subsequence
// Approach: dp[i] = 1 + max dp[j] (j < i, nums[j] < nums[i]); answer = max dp.
//   Memoization (index, prev), O(n^2) tabulation, and O(n log n) tails + lower_bound.
// Time: O(n^2) DP, O(n log n) tails   Space: O(n) (memo O(n^2))
#include <bits/stdc++.h>
using namespace std;

// f(i, prev): LIS from index i when the last taken index is prev (-1 = none)
int lisMemo(int i, int prev, const vector<int>& a, vector<vector<int>>& memo) {
    if (i == (int)a.size()) return 0;
    int& res = memo[i][prev + 1];                            // shift prev by 1 so -1 fits
    if (res != -1) return res;
    res = lisMemo(i + 1, prev, a, memo);                     // skip a[i]
    if (prev == -1 || a[i] > a[prev]) res = max(res, 1 + lisMemo(i + 1, i, a, memo)); // take
    return res;
}

int lisTab(const vector<int>& a) {
    int n = a.size(), best = 0;
    vector<int> dp(n, 1);                                    // each element alone
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++)
            if (a[j] < a[i]) dp[i] = max(dp[i], dp[j] + 1);  // extend LIS ending at j
        best = max(best, dp[i]);
    }
    return best;
}

int lisFast(const vector<int>& a) {
    vector<int> tails;                                       // tails[k] = min tail of length k+1
    for (int x : a) {
        auto it = lower_bound(tails.begin(), tails.end(), x); // strict increase => lower_bound
        if (it == tails.end()) tails.push_back(x);
        else *it = x;
    }
    return tails.size();
}

int main() {
    vector<pair<vector<int>, int>> tests = {
        {{10, 9, 2, 5, 3, 7, 101, 18}, 4}, {{7, 7, 7, 7}, 1}, {{0, 1, 0, 3, 2, 3}, 4}, {{5}, 1},
    };
    for (auto& [a, expected] : tests) {
        vector<vector<int>> memo(a.size(), vector<int>(a.size() + 1, -1));
        cout << "expected " << expected << " vs got memo=" << lisMemo(0, -1, a, memo)
             << " tab=" << lisTab(a) << " fast=" << lisFast(a) << "\n";
    }
    return 0;
}
