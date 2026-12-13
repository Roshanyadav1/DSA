// #49 Longest common prefix
// Approach: vertical scan; compare column i of every string against strs[0][i].
// Time: O(S) where S = total characters   Space: O(1) extra
#include <bits/stdc++.h>
using namespace std;

string longestCommonPrefix(const vector<string>& strs) {
    const string& first = strs[0];
    for (int i = 0; i < (int)first.size(); i++) {
        char c = first[i];
        for (size_t k = 1; k < strs.size(); k++)
            // string k ended OR differs in this column -> prefix is first[0..i-1]
            if (i == (int)strs[k].size() || strs[k][i] != c) return first.substr(0, i);
    }
    return first;
}

int main() {
    vector<pair<vector<string>, string>> tests = {
        {{"flower", "flow", "flight"}, "fl"}, {{"dog", "racecar", "car"}, ""}, {{"ab", "a"}, "a"}, {{"alone"}, "alone"}};
    for (auto& [strs, expected] : tests)
        cout << "expected \"" << expected << "\" vs got \"" << longestCommonPrefix(strs) << "\"\n";
    return 0;
}
