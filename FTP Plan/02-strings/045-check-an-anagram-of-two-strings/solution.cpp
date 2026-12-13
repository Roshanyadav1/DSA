// #45 Check an anagram of two strings
// Approach: 26-slot frequency array: +1 for chars of s, -1 for chars of t; all must end at 0.
// Time: O(n)   Space: O(1) (fixed alphabet)
#include <bits/stdc++.h>
using namespace std;

bool isAnagram(const string& s, const string& t) {
    if (s.size() != t.size()) return false;   // different lengths can't match
    int cnt[26] = {0};
    for (size_t i = 0; i < s.size(); i++) {
        cnt[s[i] - 'a']++;
        cnt[t[i] - 'a']--;
    }
    for (int c : cnt)
        if (c != 0) return false;             // some letter is unbalanced
    return true;
}

int main() {
    cout << boolalpha;
    vector<tuple<string, string, bool>> tests = {
        {"anagram", "nagaram", true}, {"rat", "car", false}, {"a", "ab", false}, {"aacc", "ccac", false}};
    for (auto& [s, t, expected] : tests)
        cout << s << " / " << t << ": expected " << expected << " vs got " << isAnagram(s, t) << "\n";
    return 0;
}
