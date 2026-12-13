/*
 * Problem : Non-overlapping Intervals (LeetCode 435)
 * Approach: Greedy activity selection. Sort by end time, keep every interval that starts
 *           at or after the last kept end. Answer = n - kept.
 * Time    : O(n log n)
 * Space   : O(1) extra (ignoring sort stack)
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; }); // by end
        int kept = 0;
        int lastEnd = INT_MIN;                    // end of the last kept interval
        for (auto& iv : intervals) {
            if (iv[0] >= lastEnd) {               // touching is allowed, so >=
                kept++;
                lastEnd = iv[1];                  // keep it: earliest end so far
            }
            // else: overlaps the kept one, which ends earlier -> remove this one
        }
        return (int)intervals.size() - kept;
    }
};

int main() {
    Solution s;
    vector<pair<vector<vector<int>>, int>> tests = {
        {{{1, 2}, {2, 3}, {3, 4}, {1, 3}}, 1},
        {{{1, 2}, {1, 2}, {1, 2}}, 2},
        {{{1, 2}, {2, 3}}, 0},
        {{{1, 10}, {2, 3}, {4, 5}}, 1},
    };
    for (auto& [iv, expected] : tests) {
        cout << "intervals = [";
        for (size_t i = 0; i < iv.size(); i++)
            cout << "[" << iv[i][0] << "," << iv[i][1] << "]" << (i + 1 < iv.size() ? "," : "");
        cout << "] -> " << s.eraseOverlapIntervals(iv) << " (expected " << expected << ")\n";
    }
    return 0;
}
