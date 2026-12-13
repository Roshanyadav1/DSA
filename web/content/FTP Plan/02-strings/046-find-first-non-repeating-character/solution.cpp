// #46 Find first non-repeating character
// Approach: pass 1 counts each letter; pass 2 scans s in order and returns first index with count 1.
// Time: O(n)   Space: O(1) (26 counters)
#include <bits/stdc++.h>
using namespace std;

int firstUniqChar(const string& s) {
    int freq[26] = {0};
    for (char c : s) freq[c - 'a']++;
    for (int i = 0; i < (int)s.size(); i++)   // scan the STRING, not the table, to respect order
        if (freq[s[i] - 'a'] == 1) return i;
    return -1;
}

int main() {
    vector<pair<string, int>> tests = {{"leetcode", 0}, {"loveleetcode", 2}, {"aabb", -1}, {"aabbc", 4}};
    for (auto& [s, expected] : tests)
        cout << "\"" << s << "\": expected " << expected << " vs got " << firstUniqChar(s) << "\n";
    return 0;
}
