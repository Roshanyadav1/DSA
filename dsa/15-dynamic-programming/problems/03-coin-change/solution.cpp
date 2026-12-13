/*
 * Problem : Coin Change (LeetCode 322)
 * Approach: Unbounded-knapsack DP.
 *           dp[a] = min coins to form amount a = min over coins c of dp[a - c] + 1
 *           Versions: memoization and tabulation.
 * Time    : O(amount * k), k = number of coin types
 * Space   : O(amount)
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // ---------- Memoization (top-down) ----------
    int coinChangeMemo(vector<int>& coins, int amount) {
        vector<int> memo(amount + 1, -2);            // -2 = not computed, -1 = impossible
        return helper(amount, coins, memo);
    }

    // ---------- Tabulation (bottom-up, submit this) ----------
    int coinChange(vector<int>& coins, int amount) {
        const int INF = amount + 1;                  // more coins than could ever be needed
        vector<int> dp(amount + 1, INF);
        dp[0] = 0;                                   // base: 0 coins make amount 0
        for (int a = 1; a <= amount; a++) {          // smaller amounts are ready first
            for (int c : coins) {
                if (c <= a)                          // coin fits (also guards huge coins)
                    dp[a] = min(dp[a], dp[a - c] + 1); // use coin c as the last coin
            }
        }
        return dp[amount] >= INF ? -1 : dp[amount];
    }

private:
    int helper(int a, vector<int>& coins, vector<int>& memo) {
        if (a == 0) return 0;                        // exact hit
        if (memo[a] != -2) return memo[a];           // cached (could be -1)
        int best = INT_MAX;
        for (int c : coins) {
            if (c > a) continue;                     // would overshoot
            int sub = helper(a - c, coins, memo);
            if (sub != -1) best = min(best, sub + 1); // only extend reachable sub-amounts
        }
        return memo[a] = (best == INT_MAX ? -1 : best);
    }
};

int main() {
    Solution s;
    struct Test { vector<int> coins; int amount; int expected; };
    vector<Test> tests = {
        {{1, 2, 5}, 11, 3},
        {{2}, 3, -1},
        {{1, 3, 4}, 6, 2},
        {{1}, 0, 0},
        {{186, 419, 83, 408}, 6249, 20},
    };
    for (auto& t : tests) {
        cout << "coins = [";
        for (size_t i = 0; i < t.coins.size(); i++) cout << t.coins[i] << (i + 1 < t.coins.size() ? ", " : "");
        cout << "], amount = " << t.amount
             << " | memo: " << s.coinChangeMemo(t.coins, t.amount)
             << " | tabulation: " << s.coinChange(t.coins, t.amount)
             << " | expected: " << t.expected << "\n";
    }
    return 0;
}
