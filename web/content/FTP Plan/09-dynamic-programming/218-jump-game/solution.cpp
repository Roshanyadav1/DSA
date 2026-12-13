// #218 Jump Game
// Approach: good[i] = OR good[j] for j in (i, i + nums[i]], good[n-1] = true, fill right to left.
//   Memoization + tabulation, then the O(n) greedy "farthest reach" for comparison.
// Time: O(n^2) DP, O(n) greedy   Space: O(n) DP, O(1) greedy
#include <bits/stdc++.h>
using namespace std;

// memo: -1 unknown, 0 bad, 1 good
bool canMemo(int i, const vector<int>& a, vector<int>& memo) {
    int n = a.size();
    if (i == n - 1) return true;
    if (memo[i] != -1) return memo[i];
    for (int j = i + 1; j <= min(n - 1, i + a[i]); j++)
        if (canMemo(j, a, memo)) return memo[i] = 1;
    return memo[i] = 0;
}

bool canTab(const vector<int>& a) {
    int n = a.size();
    vector<bool> good(n, false);
    good[n - 1] = true;
    for (int i = n - 2; i >= 0; i--)                          // targets to the right are ready
        for (int j = i + 1; j <= min(n - 1, i + a[i]) && !good[i]; j++)
            if (good[j]) good[i] = true;
    return good[0];
}

bool canGreedy(const vector<int>& a) {
    int far = 0;                                              // farthest reachable index
    for (int i = 0; i < (int)a.size(); i++) {
        if (i > far) return false;                            // i is unreachable
        far = max(far, i + a[i]);
    }
    return true;
}

int main() {
    vector<pair<vector<int>, bool>> tests = {
        {{2, 3, 1, 1, 4}, true}, {{3, 2, 1, 0, 4}, false}, {{0}, true}, {{0, 1}, false}, {{2, 0, 0}, true},
    };
    cout << boolalpha;
    for (auto& [a, expected] : tests) {
        vector<int> memo(a.size(), -1);
        cout << "expected " << expected << " vs got memo=" << canMemo(0, a, memo)
             << " tab=" << canTab(a) << " greedy=" << canGreedy(a) << "\n";
    }
    return 0;
}
