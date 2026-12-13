// Problem: Combination Sum (LeetCode 39)
// Approach: Backtracking with a start index (no order duplicates), recurse with the SAME
//           index to allow reuse, and break early because candidates are sorted.
// Time: O(N^(T/M + 1)) worst case   Space: O(T/M) recursion depth (excluding output)
#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<vector<int>> result;
    vector<int> path;

    void dfs(const vector<int>& c, int start, int remain) {
        if (remain == 0) {                       // base case: exact sum reached
            result.push_back(path);
            return;
        }
        for (int i = start; i < (int)c.size(); i++) {
            if (c[i] > remain) break;            // prune: sorted, so later ones are bigger too
            path.push_back(c[i]);                // choose
            dfs(c, i, remain - c[i]);            // explore (i, not i+1 -> c[i] may be reused)
            path.pop_back();                     // un-choose
        }
    }

public:
    vector<vector<int>> combinationSum(vector<int> candidates, int target) {
        sort(candidates.begin(), candidates.end());   // needed for the 'break' prune
        result.clear();
        path.clear();
        dfs(candidates, 0, target);
        return result;
    }
};

static void print(const vector<vector<int>>& res) {
    cout << "[";
    for (size_t i = 0; i < res.size(); i++) {
        cout << "[";
        for (size_t j = 0; j < res[i].size(); j++) cout << res[i][j] << (j + 1 < res[i].size() ? "," : "");
        cout << "]" << (i + 1 < res.size() ? "," : "");
    }
    cout << "]\n";
}

int main() {
    Solution sol;
    print(sol.combinationSum({2, 3, 6, 7}, 7));  // expected [[2,2,3],[7]]
    print(sol.combinationSum({2, 3, 5}, 8));     // expected [[2,2,2,2],[2,3,3],[3,5]]
    print(sol.combinationSum({2}, 1));           // expected []
    return 0;
}
