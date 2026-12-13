// #203 Coin Change Problem (number of combinations, unlimited coins)
// Approach: unbounded-knapsack counting.
//   dp[i][a] = dp[i-1][a] + dp[i][a-c]; dp[*][0] = 1.
//   Memoization + 1D tabulation (coins outer, amount ascending => combinations).
// Time: O(n * amount)   Space: O(amount) tabulation, O(n * amount) memo
#include <bits/stdc++.h>
using namespace std;

// Memo: f(i, a) = ways to make a using coins[i..n-1]
long long countMemo(int i, int a, const vector<int>& coins, vector<vector<long long>>& memo) {
    if (a == 0) return 1;                                  // found one combination
    if (i == (int)coins.size()) return 0;                  // no coins left
    long long& res = memo[i][a];
    if (res != -1) return res;
    res = countMemo(i + 1, a, coins, memo);                // skip coin i forever
    if (coins[i] <= a) res += countMemo(i, a - coins[i], coins, memo); // use it, stay on i
    return res;
}

long long countTab(const vector<int>& coins, int amount) {
    vector<long long> dp(amount + 1, 0);
    dp[0] = 1;                                             // empty combination
    for (int c : coins)                                    // coins outer => no permutations
        for (int a = c; a <= amount; a++)                  // ascending => coin reusable
            dp[a] += dp[a - c];
    return dp[amount];
}

int main() {
    struct T { vector<int> coins; int amount; long long expected; };
    vector<T> tests = {{{1, 2, 5}, 5, 4}, {{2}, 3, 0}, {{10}, 10, 1}, {{1, 2, 3}, 0, 1}};
    for (auto& t : tests) {
        vector<vector<long long>> memo(t.coins.size(), vector<long long>(t.amount + 1, -1));
        cout << "amount=" << t.amount << "  expected " << t.expected
             << " vs got memo=" << countMemo(0, t.amount, t.coins, memo)
             << " tab=" << countTab(t.coins, t.amount) << "\n";
    }
    return 0;
}
