// Problem : Longest Common Prefix (LeetCode 14)
// Approach: Vertical scan — compare column i of every string against strs[0][i].
// Time    : O(S) where S = total characters (stops at first mismatch)
// Space   : O(1) extra
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string longestCommonPrefix(vector<string>& strs) {
        const string& first = strs[0];
        for (int i = 0; i < (int)first.size(); i++) {
            char c = first[i];                       // candidate char for column i
            for (int k = 1; k < (int)strs.size(); k++) {
                // string k ended OR has a different char -> prefix is first[0..i-1]
                if (i == (int)strs[k].size() || strs[k][i] != c)
                    return first.substr(0, i);
            }
        }
        return first;                                // every column of strs[0] matched
    }

    // Alternative: after sorting, only the first and last strings need comparing.
    string lcpSorted(vector<string> strs) {
        sort(strs.begin(), strs.end());
        const string &a = strs.front(), &b = strs.back();
        int i = 0;
        while (i < (int)min(a.size(), b.size()) && a[i] == b[i]) i++;
        return a.substr(0, i);
    }
};

int main() {
    Solution sol;
    vector<pair<vector<string>, string>> tests = {
        {{"flower", "flow", "flight"}, "fl"},
        {{"dog", "racecar", "car"}, ""},
        {{"interview", "internet", "interval", "internal"}, "inter"},
        {{"ab", "a"}, "a"},
        {{"alone"}, "alone"},
    };
    for (auto& [strs, expected] : tests)
        cout << '"' << sol.longestCommonPrefix(strs) << "\" (sorted method: \"" << sol.lcpSorted(strs)
             << "\")  expected \"" << expected << "\"\n";
    return 0;
}
