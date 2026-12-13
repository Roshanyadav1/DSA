/*
 * Problem : Climbing Stairs (LeetCode 70)
 * Approach: DP. ways(n) = ways(n-1) + ways(n-2)  (last move was 1 or 2 steps)
 *           Shown in four stages: recursion, memoization, tabulation, O(1) space.
 * Time    : O(n) for memo / tabulation / optimised (recursion is O(2^n))
 * Space   : O(n) for memo & tabulation, O(1) for the optimised version
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // ---------- Stage 1: plain recursion (exponential, for understanding only) ----------
    int climbRecursive(int n) {
        if (n <= 1) return 1;                                  // step 0 or 1: one way
        return climbRecursive(n - 1) + climbRecursive(n - 2);  // last move 1-step or 2-step
    }

    // ---------- Stage 2: memoization (top-down) ----------
    int climbMemo(int n) {
        vector<int> memo(n + 1, -1);                           // -1 = not computed yet
        return helper(n, memo);
    }

    // ---------- Stage 3: tabulation (bottom-up) ----------
    int climbTab(int n) {
        vector<int> dp(n + 1, 0);
        dp[0] = 1;                                             // base: already at the start
        if (n >= 1) dp[1] = 1;                                 // base: one single step
        for (int i = 2; i <= n; i++)
            dp[i] = dp[i - 1] + dp[i - 2];                     // transition
        return dp[n];
    }

    // ---------- Stage 4: space-optimised (the one to submit) ----------
    int climbStairs(int n) {
        int prev2 = 1, prev1 = 1;                              // dp[i-2], dp[i-1]
        for (int i = 2; i <= n; i++) {
            int cur = prev1 + prev2;                           // dp[i]
            prev2 = prev1;                                     // slide the window forward
            prev1 = cur;
        }
        return prev1;                                          // dp[n]
    }

private:
    int helper(int i, vector<int>& memo) {
        if (i <= 1) return 1;
        if (memo[i] != -1) return memo[i];                     // reuse cached answer
        return memo[i] = helper(i - 1, memo) + helper(i - 2, memo);
    }
};

int main() {
    Solution s;
    vector<pair<int, int>> tests = {{2, 2}, {3, 3}, {5, 8}, {1, 1}, {45, 1836311903}};
    for (auto [n, expected] : tests) {
        // plain recursion is O(2^n): only run it for small n
        string rec = (n <= 30) ? to_string(s.climbRecursive(n)) : "skipped (too slow)";
        cout << "n = " << n
             << " | recursion: " << rec
             << " | memo: " << s.climbMemo(n)
             << " | tabulation: " << s.climbTab(n)
             << " | optimised: " << s.climbStairs(n)
             << " | expected: " << expected << "\n";
    }
    return 0;
}
