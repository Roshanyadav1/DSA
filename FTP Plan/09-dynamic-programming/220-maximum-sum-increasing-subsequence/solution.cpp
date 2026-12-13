// #220 Maximum Sum Increasing Subsequence
// Approach: LIS template with sums. dp[i] = arr[i] + max dp[j] (j < i, arr[j] < arr[i]);
//   answer = max dp. Memoization (index, prev) + tabulation with parent pointers.
// Time: O(n^2)   Space: O(n) (memo O(n^2))
#include <bits/stdc++.h>
using namespace std;

// f(i, prev): best sum from index i when the last taken index is prev (-1 = none)
long long msisMemo(int i, int prev, const vector<int>& a, vector<vector<long long>>& memo) {
    if (i == (int)a.size()) return 0;
    long long& res = memo[i][prev + 1];
    if (res != -1) return res;
    res = msisMemo(i + 1, prev, a, memo);                     // skip a[i]
    if (prev == -1 || a[i] > a[prev]) res = max(res, a[i] + msisMemo(i + 1, i, a, memo)); // take
    return res;
}

long long msisTab(const vector<int>& a, vector<int>& seq) {
    int n = a.size(), bestEnd = 0;
    vector<long long> dp(n);
    vector<int> parent(n, -1);
    for (int i = 0; i < n; i++) {
        dp[i] = a[i];                                         // a[i] alone
        for (int j = 0; j < i; j++)
            if (a[j] < a[i] && dp[j] + a[i] > dp[i]) {
                dp[i] = dp[j] + a[i];
                parent[i] = j;
            }
        if (dp[i] > dp[bestEnd]) bestEnd = i;
    }
    for (int i = bestEnd; i != -1; i = parent[i]) seq.push_back(a[i]);
    reverse(seq.begin(), seq.end());
    return dp[bestEnd];
}

int main() {
    vector<pair<vector<int>, long long>> tests = {
        {{1, 101, 2, 3, 100, 4, 5}, 106}, {{10, 5, 4, 3}, 10}, {{3, 4, 5, 10}, 22}, {{7}, 7},
    };
    for (auto& [a, expected] : tests) {
        vector<vector<long long>> memo(a.size(), vector<long long>(a.size() + 1, -1));
        vector<int> seq;
        long long tab = msisTab(a, seq);
        cout << "expected " << expected << " vs got memo=" << msisMemo(0, -1, a, memo)
             << " tab=" << tab << "  seq:";
        for (int x : seq) cout << " " << x;
        cout << "\n";
    }
    return 0;
}
