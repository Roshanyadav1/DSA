// #219 Minimum Jumps to Reach End
// Approach: dp[i] = 1 + min dp[j] for j in (i, i + nums[i]], dp[n-1] = 0, fill right to left.
//   Memoization + tabulation, then the O(n) greedy BFS-by-levels. -1 if unreachable.
// Time: O(n^2) DP, O(n) greedy   Space: O(n) DP, O(1) greedy
#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int jumpsMemo(int i, const vector<int>& a, vector<int>& memo) {
    int n = a.size();
    if (i == n - 1) return 0;
    if (memo[i] != -1) return memo[i];
    int best = INF;
    for (int j = i + 1; j <= min(n - 1, i + a[i]); j++)
        best = min(best, 1 + jumpsMemo(j, a, memo));          // jump i -> j, then best from j
    return memo[i] = min(best, INF);                          // clamp INF + 1 back to INF
}

int jumpsTab(const vector<int>& a) {
    int n = a.size();
    vector<int> dp(n, INF);
    dp[n - 1] = 0;
    for (int i = n - 2; i >= 0; i--)
        for (int j = i + 1; j <= min(n - 1, i + a[i]); j++)
            if (dp[j] != INF) dp[i] = min(dp[i], dp[j] + 1);
    return dp[0] == INF ? -1 : dp[0];
}

int jumpsGreedy(const vector<int>& a) {
    int n = a.size(), jumps = 0, curEnd = 0, far = 0;
    for (int i = 0; i < n - 1; i++) {                         // stop before the last index
        far = max(far, i + a[i]);                             // best reach from this level
        if (i == curEnd) {                                    // level finished: take a jump
            if (far <= i) return -1;                          // cannot move past i
            jumps++;
            curEnd = far;
        }
    }
    return jumps;
}

int main() {
    vector<pair<vector<int>, int>> tests = {
        {{2, 3, 1, 1, 4}, 2}, {{1, 0, 3}, -1}, {{0}, 0}, {{2, 3, 0, 1, 4}, 2},
        {{1, 3, 5, 8, 9, 2, 6, 7, 6, 8, 9}, 3},
    };
    for (auto& [a, expected] : tests) {
        vector<int> memo(a.size(), -1);
        int m = jumpsMemo(0, a, memo);
        cout << "expected " << expected << " vs got memo=" << (m >= INF ? -1 : m)
             << " tab=" << jumpsTab(a) << " greedy=" << jumpsGreedy(a) << "\n";
    }
    return 0;
}
