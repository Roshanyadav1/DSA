// #202 Climbing Stairs
// Approach: ways to reach step i = ways(i-1) + ways(i-2) (last move was 1 or 2 steps).
//   dp[0] = dp[1] = 1. Memoization, tabulation and O(1)-space versions.
// Time: O(n)   Space: O(n) memo/table, O(1) optimised
#include <bits/stdc++.h>
using namespace std;

long long waysMemo(int i, vector<long long>& memo) {
    if (i <= 1) return 1;                       // step 0 or 1: exactly one way
    if (memo[i] != -1) return memo[i];
    return memo[i] = waysMemo(i - 1, memo) + waysMemo(i - 2, memo);
}

long long waysTab(int n) {
    vector<long long> dp(max(n + 1, 2));
    dp[0] = dp[1] = 1;
    for (int i = 2; i <= n; i++) dp[i] = dp[i - 1] + dp[i - 2];
    return dp[n];
}

long long waysOpt(int n) {
    long long prev2 = 1, prev1 = 1;             // dp[0], dp[1]
    for (int i = 2; i <= n; i++) {
        long long cur = prev1 + prev2;
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

int main() {
    vector<pair<int, long long>> tests = {{3, 3}, {5, 8}, {1, 1}, {2, 2}, {45, 1836311903LL}};
    for (auto& [n, expected] : tests) {
        vector<long long> memo(n + 1, -1);
        cout << "n=" << n << "  expected " << expected
             << " vs got memo=" << waysMemo(n, memo)
             << " tab=" << waysTab(n)
             << " opt=" << waysOpt(n) << "\n";
    }
    return 0;
}
