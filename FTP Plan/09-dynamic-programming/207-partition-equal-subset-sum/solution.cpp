// #207 Partition Equal Subset Sum
// Approach: equal halves <=> a subset sums to total/2 (subset-sum DP).
//   dp[s] |= dp[s - x], dp[0] = true, s loop descending. Memo version included.
// Time: O(n * total/2)   Space: O(total/2) tabulation, O(n * total/2) memo
#include <bits/stdc++.h>
using namespace std;

bool reachMemo(int i, int s, const vector<int>& a, vector<vector<int>>& memo) {
    if (s == 0) return true;
    if (i == (int)a.size() || s < 0) return false;
    int& res = memo[i][s];
    if (res != -1) return res;
    res = reachMemo(i + 1, s, a, memo) ||                     // put a[i] in the other half
          (a[i] <= s && reachMemo(i + 1, s - a[i], a, memo)); // put a[i] in this half
    return res;
}

bool canPartitionMemo(const vector<int>& a) {
    int total = accumulate(a.begin(), a.end(), 0);
    if (total % 2) return false;                              // odd total can't split evenly
    vector<vector<int>> memo(a.size(), vector<int>(total / 2 + 1, -1));
    return reachMemo(0, total / 2, a, memo);
}

bool canPartitionTab(const vector<int>& a) {
    int total = accumulate(a.begin(), a.end(), 0);
    if (total % 2) return false;
    int target = total / 2;
    vector<bool> dp(target + 1, false);
    dp[0] = true;                                             // empty subset
    for (int x : a) {
        for (int s = target; s >= x; s--)                     // descending: use x at most once
            if (dp[s - x]) dp[s] = true;
        if (dp[target]) return true;                          // early exit
    }
    return dp[target];
}

int main() {
    vector<pair<vector<int>, bool>> tests = {
        {{1, 5, 11, 5}, true}, {{1, 2, 3, 5}, false}, {{2}, false}, {{2, 2}, true}, {{1, 2, 5}, false},
    };
    cout << boolalpha;
    for (auto& [a, expected] : tests)
        cout << "expected " << expected << " vs got memo=" << canPartitionMemo(a)
             << " tab=" << canPartitionTab(a) << "\n";
    return 0;
}
