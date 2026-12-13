// #40 Maximum profit from stock prices
// Approach: sweep once keeping the cheapest price so far; profit if sold today = price - minSoFar.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

int maxProfit(const vector<int>& prices) {
    if (prices.empty()) return 0;
    int minSoFar = prices[0], best = 0;              // best starts at 0: not trading is allowed
    for (size_t i = 1; i < prices.size(); i++) {
        best = max(best, prices[i] - minSoFar);      // sell today
        minSoFar = min(minSoFar, prices[i]);         // today may be the best future buy day
    }
    return best;
}

int main() {
    vector<pair<vector<int>, int>> tests = {
        {{7, 1, 5, 3, 6, 4}, 5},
        {{7, 6, 4, 3, 1}, 0},
        {{2, 4, 1}, 2},
    };
    for (auto& [prices, expected] : tests)
        cout << "expected " << expected << " vs got " << maxProfit(prices) << '\n';
    return 0;
}
