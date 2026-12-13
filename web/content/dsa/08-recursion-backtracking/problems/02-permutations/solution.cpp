// Problem: Permutations (LeetCode 46)
// Approach: Backtracking - at each position try every unused element (used[] array).
// Time: O(n * n!)   Space: O(n) recursion + path + used (excluding output)
#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<vector<int>> result;
    vector<int> path;
    vector<bool> used;

    void dfs(const vector<int>& nums) {
        if (path.size() == nums.size()) {      // base case: every element placed
            result.push_back(path);
            return;
        }
        for (int i = 0; i < (int)nums.size(); i++) {
            if (used[i]) continue;             // each element used exactly once
            used[i] = true;                    // choose
            path.push_back(nums[i]);
            dfs(nums);                         // explore
            path.pop_back();                   // un-choose
            used[i] = false;
        }
    }

public:
    vector<vector<int>> permute(const vector<int>& nums) {
        result.clear();
        path.clear();
        used.assign(nums.size(), false);
        dfs(nums);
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
    print(sol.permute({1, 2, 3}));  // expected [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]
    print(sol.permute({0, 1}));     // expected [[0,1],[1,0]]
    print(sol.permute({1}));        // expected [[1]]
    return 0;
}
