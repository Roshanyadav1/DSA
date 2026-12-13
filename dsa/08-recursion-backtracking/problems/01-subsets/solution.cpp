// Problem: Subsets (LeetCode 78)
// Approach: Backtracking - for each element decide take / skip.
//           choose (push) -> explore (recurse) -> un-choose (pop).
// Time: O(n * 2^n)   Space: O(n) recursion + path (excluding output)
#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<vector<int>> result;
    vector<int> path;   // current partial subset (shared across the whole search)

    void dfs(const vector<int>& nums, int i) {
        if (i == (int)nums.size()) {       // base case: decided for every element
            result.push_back(path);        // store a COPY of the current subset
            return;
        }
        path.push_back(nums[i]);           // choose: take nums[i]
        dfs(nums, i + 1);                  // explore
        path.pop_back();                   // un-choose: restore path
        dfs(nums, i + 1);                  // skip nums[i]
    }

public:
    vector<vector<int>> subsets(const vector<int>& nums) {
        result.clear();
        path.clear();
        dfs(nums, 0);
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
    print(sol.subsets({1, 2, 3}));  // expected [[1,2,3],[1,2],[1,3],[1],[2,3],[2],[3],[]]
    print(sol.subsets({0}));        // expected [[0],[]]
    print(sol.subsets({5, 9}));     // expected [[5,9],[5],[9],[]]
    return 0;
}
