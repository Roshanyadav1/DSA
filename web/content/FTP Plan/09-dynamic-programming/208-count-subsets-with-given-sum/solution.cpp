// #208 Count Subsets with Given Sum
// Approach: counting 0/1 knapsack.
//   dp[i][s] = dp[i-1][s] + dp[i-1][s - a[i-1]], only dp[0][0] = 1 (handles zeros).
//   Memoization + 1D tabulation (s descending down to x inclusive). Mod 1e9+7.
// Time: O(n * target)   Space: O(target) tabulation, O(n * target) memo
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

long long countMemo(int i, int s, const vector<int>& a, vector<vector<long long>>& memo) {
    if (i == (int)a.size()) return s == 0 ? 1 : 0;           // used all elements: valid iff sum hit
    long long& res = memo[i][s];
    if (res != -1) return res;
    res = countMemo(i + 1, s, a, memo);                       // skip a[i]
    if (a[i] <= s) res = (res + countMemo(i + 1, s - a[i], a, memo)) % MOD; // take a[i]
    return res;
}

long long countTab(const vector<int>& a, int target) {
    vector<long long> dp(target + 1, 0);
    dp[0] = 1;                                                // only the empty subset initially
    for (int x : a)
        for (int s = target; s >= x; s--)                     // includes s = 0 when x = 0 (doubles dp[0])
            dp[s] = (dp[s] + dp[s - x]) % MOD;
    return dp[target];
}

int main() {
    struct T { vector<int> a; int target; long long expected; };
    vector<T> tests = {
        {{1, 2, 3, 3}, 6, 3},
        {{0, 1}, 1, 2},
        {{0, 0, 1}, 1, 4},
        {{5, 2, 3, 10, 6, 8}, 10, 3},
        {{1, 1, 1}, 5, 0},
    };
    for (auto& t : tests) {
        vector<vector<long long>> memo(t.a.size(), vector<long long>(t.target + 1, -1));
        cout << "target=" << t.target << "  expected " << t.expected
             << " vs got memo=" << countMemo(0, t.target, t.a, memo)
             << " tab=" << countTab(t.a, t.target) << "\n";
    }
    return 0;
}
