// Problem : Best Time to Buy and Sell Stock (LeetCode 121)
// Approach: Running minimum — for each sell day, the best buy is the cheapest earlier price.
// Time    : O(n)
// Space   : O(1)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int minSoFar = prices[0];   // cheapest buy price seen so far
        int best = 0;               // 0 = "don't trade"
        for (int i = 1; i < (int)prices.size(); i++) {
            best = max(best, prices[i] - minSoFar);  // profit if we sell today
            minSoFar = min(minSoFar, prices[i]);     // maybe today is a better buy day
        }
        return best;
    }
};

int main() {
    Solution sol;
    vector<pair<vector<int>, int>> tests = {
        {{7, 1, 5, 3, 6, 4}, 5},
        {{7, 6, 4, 3, 1}, 0},
        {{2, 4, 1}, 2},
        {{5}, 0},
    };
    for (auto& [prices, expected] : tests)
        cout << "maxProfit = " << sol.maxProfit(prices) << "  (expected " << expected << ")\n";
    return 0;
}
