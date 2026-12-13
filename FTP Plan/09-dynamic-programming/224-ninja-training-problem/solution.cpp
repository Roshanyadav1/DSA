// #224 Ninja Training Problem
// Approach: state = (day, activity done that day).
//   dp[i][a] = points[i][a] + max over b != a of dp[i-1][b], dp[0][a] = points[0][a].
//   Memoization f(day, last banned) + tabulation + O(1)-space rolling version.
// Time: O(n * 9)   Space: O(n * 3) table, O(1) rolling
#include <bits/stdc++.h>
using namespace std;

// f(day, last): best for days 0..day when activity `last` can't be used on `day` (3 = none banned)
int ninjaMemo(int day, int last, const vector<array<int, 3>>& p, vector<array<int, 4>>& memo) {
    if (day < 0) return 0;
    int& res = memo[day][last];
    if (res != -1) return res;
    res = 0;
    for (int a = 0; a < 3; a++)
        if (a != last) res = max(res, p[day][a] + ninjaMemo(day - 1, a, p, memo)); // a bans day-1's a
    return res;
}

int ninjaTab(const vector<array<int, 3>>& p) {
    int n = p.size();
    vector<array<int, 3>> dp(n);
    dp[0] = p[0];
    for (int i = 1; i < n; i++)
        for (int a = 0; a < 3; a++) {
            int bestPrev = 0;
            for (int b = 0; b < 3; b++)
                if (b != a) bestPrev = max(bestPrev, dp[i - 1][b]); // yesterday must differ
            dp[i][a] = p[i][a] + bestPrev;
        }
    return *max_element(dp[n - 1].begin(), dp[n - 1].end());
}

int ninjaRolling(const vector<array<int, 3>>& p) {
    array<int, 3> prev = p[0];
    for (size_t i = 1; i < p.size(); i++) {
        array<int, 3> cur;
        for (int a = 0; a < 3; a++)
            cur[a] = p[i][a] + max(prev[(a + 1) % 3], prev[(a + 2) % 3]); // the two other activities
        prev = cur;
    }
    return *max_element(prev.begin(), prev.end());
}

int main() {
    vector<pair<vector<array<int, 3>>, int>> tests = {
        {{{10, 40, 70}, {20, 50, 80}, {30, 60, 90}}, 210},
        {{{1, 2, 5}, {3, 1, 1}, {3, 3, 3}}, 11},
        {{{10, 50, 1}, {5, 100, 11}}, 110},
        {{{7, 3, 9}}, 9},
    };
    for (auto& [p, expected] : tests) {
        vector<array<int, 4>> memo(p.size());
        for (auto& row : memo) row.fill(-1);
        cout << "expected " << expected << " vs got memo=" << ninjaMemo(p.size() - 1, 3, p, memo)
             << " tab=" << ninjaTab(p) << " rolling=" << ninjaRolling(p) << "\n";
    }
    return 0;
}
