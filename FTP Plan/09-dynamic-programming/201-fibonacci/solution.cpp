// #201 Fibonacci (DP approach)
// Approach: dp[i] = dp[i-1] + dp[i-2], dp[0] = 0, dp[1] = 1.
//   Shown three ways: memoization (top-down), tabulation (bottom-up),
//   and space-optimised tabulation with two rolling variables.
// Time: O(n)   Space: O(n) memo/table, O(1) optimised
#include <bits/stdc++.h>
using namespace std;

// 1) Memoization: plain recursion + cache
long long fibMemo(int n, vector<long long>& memo) {
    if (n <= 1) return n;                       // base cases F(0)=0, F(1)=1
    if (memo[n] != -1) return memo[n];          // already solved
    return memo[n] = fibMemo(n - 1, memo) + fibMemo(n - 2, memo);
}

// 2) Tabulation: fill dp[0..n] left to right
long long fibTab(int n) {
    if (n <= 1) return n;
    vector<long long> dp(n + 1);
    dp[0] = 0;
    dp[1] = 1;
    for (int i = 2; i <= n; i++) dp[i] = dp[i - 1] + dp[i - 2];
    return dp[n];
}

// 3) Space-optimised: only the last two values are needed
long long fibOpt(int n) {
    if (n <= 1) return n;
    long long prev2 = 0, prev1 = 1;
    for (int i = 2; i <= n; i++) {
        long long cur = prev1 + prev2;
        prev2 = prev1;                          // slide the window forward
        prev1 = cur;
    }
    return prev1;
}

int main() {
    vector<pair<int, long long>> tests = {{10, 55}, {0, 0}, {1, 1}, {6, 8}, {50, 12586269025LL}};
    for (auto& [n, expected] : tests) {
        vector<long long> memo(n + 1, -1);
        cout << "n=" << n << "  expected " << expected
             << " vs got memo=" << fibMemo(n, memo)
             << " tab=" << fibTab(n)
             << " opt=" << fibOpt(n) << "\n";
    }
    return 0;
}
