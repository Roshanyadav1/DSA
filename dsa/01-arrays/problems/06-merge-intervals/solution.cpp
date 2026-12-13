// Problem : Merge Intervals (LeetCode 56)
// Approach: Sort by start, then sweep: extend the last merged interval or start a new one.
// Time    : O(n log n)
// Space   : O(n) for the result
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end());   // lexicographic -> by start, then end
        vector<vector<int>> res;
        for (auto& cur : intervals) {
            if (res.empty() || res.back()[1] < cur[0]) {
                res.push_back(cur);                 // gap before cur -> new block
            } else {
                // overlap (or touch): extend; max handles fully-nested intervals
                res.back()[1] = max(res.back()[1], cur[1]);
            }
        }
        return res;
    }
};

void print(const vector<vector<int>>& v) {
    cout << '[';
    for (int i = 0; i < (int)v.size(); i++)
        cout << '[' << v[i][0] << ',' << v[i][1] << ']' << (i + 1 < (int)v.size() ? "," : "");
    cout << ']';
}

int main() {
    Solution sol;
    vector<pair<vector<vector<int>>, string>> tests = {
        {{{1, 3}, {2, 6}, {8, 10}, {15, 18}}, "[[1,6],[8,10],[15,18]]"},
        {{{1, 4}, {4, 5}}, "[[1,5]]"},
        {{{4, 7}, {1, 4}}, "[[1,7]]"},
        {{{1, 10}, {2, 3}, {4, 5}}, "[[1,10]]"},
    };
    for (auto& [iv, expected] : tests) {
        print(sol.merge(iv));
        cout << "  (expected " << expected << ")\n";
    }
    return 0;
}
