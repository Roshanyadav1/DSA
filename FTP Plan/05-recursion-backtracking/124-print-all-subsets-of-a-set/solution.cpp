// #124 Print all subsets of a set
// Approach: take/skip backtracking (choose -> explore -> un-choose); bitmask enumeration as a check.
// Time: O(n * 2^n)   Space: O(n) recursion + path (excluding output)
#include <bits/stdc++.h>
using namespace std;

void dfs(const vector<int>& nums, int i, vector<int>& path, vector<vector<int>>& out) {
    if (i == (int)nums.size()) {        // decided for every element
        out.push_back(path);            // copy of the current subset
        return;
    }
    path.push_back(nums[i]);            // take nums[i]
    dfs(nums, i + 1, path, out);
    path.pop_back();                    // undo
    dfs(nums, i + 1, path, out);        // skip nums[i]
}

vector<vector<int>> subsetsBitmask(const vector<int>& nums) {
    int n = nums.size();
    vector<vector<int>> out;
    for (int mask = 0; mask < (1 << n); mask++) {
        vector<int> s;
        for (int j = 0; j < n; j++)
            if (mask >> j & 1) s.push_back(nums[j]);   // bit j set => include nums[j]
        out.push_back(s);
    }
    return out;
}

string show(const vector<vector<int>>& v) {
    string r;
    for (auto& s : v) {
        r += "[";
        for (size_t j = 0; j < s.size(); j++) r += (j ? "," : "") + to_string(s[j]);
        r += "] ";
    }
    return r;
}

int main() {
    vector<int> nums = {1, 2, 3};
    vector<vector<int>> out;
    vector<int> path;
    dfs(nums, 0, path, out);
    cout << "expected [1,2,3] [1,2] [1,3] [1] [2,3] [2] [3] []\n";
    cout << "got      " << show(out) << "\n";

    auto bm = subsetsBitmask(nums), a = out;
    sort(bm.begin(), bm.end());
    sort(a.begin(), a.end());
    cout << "bitmask gives same set: expected 1 vs got " << (bm == a) << "\n";
    return 0;
}
