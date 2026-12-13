// Problem : Valid Anagram (LeetCode 242)
// Approach: 26-slot frequency array: +1 for chars of s, -1 for chars of t, all must be 0.
// Time    : O(n)
// Space   : O(1)  (fixed alphabet of 26)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isAnagram(string s, string t) {
        if (s.size() != t.size()) return false;   // different lengths can't match
        int cnt[26] = {0};
        for (int i = 0; i < (int)s.size(); i++) {
            cnt[s[i] - 'a']++;                    // 'a'->0, 'b'->1, ...
            cnt[t[i] - 'a']--;
        }
        for (int c : cnt)
            if (c != 0) return false;             // some letter is unbalanced
        return true;
    }

    // Alternative: sort both — O(n log n), shortest to write.
    bool isAnagramSort(string s, string t) {
        sort(s.begin(), s.end());
        sort(t.begin(), t.end());
        return s == t;
    }
};

int main() {
    Solution sol;
    cout << boolalpha;
    vector<tuple<string, string, bool>> tests = {
        {"anagram", "nagaram", true},
        {"rat", "car", false},
        {"a", "ab", false},
        {"aacc", "ccac", false},
    };
    for (auto& [s, t, expected] : tests)
        cout << s << " / " << t << " -> " << sol.isAnagram(s, t)
             << " (sort: " << sol.isAnagramSort(s, t) << ")  expected " << expected << '\n';
    return 0;
}
