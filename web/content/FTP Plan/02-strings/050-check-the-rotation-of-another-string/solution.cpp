// #50 Check the rotation of another string
// Approach: every rotation of s is a substring of s+s; check length then search goal in s+s.
// Time: O(n) with KMP (std::find shown, O(n^2) worst case)   Space: O(n)
#include <bits/stdc++.h>
using namespace std;

bool rotateString(const string& s, const string& goal) {
    if (s.size() != goal.size()) return false;   // must have equal length
    string doubled = s + s;                      // contains all n rotations as windows
    return doubled.find(goal) != string::npos;
}

int main() {
    cout << boolalpha;
    vector<tuple<string, string, bool>> tests = {
        {"abcde", "cdeab", true}, {"abcde", "abced", false}, {"aaa", "aaa", true}, {"aa", "a", false}};
    for (auto& [s, g, expected] : tests)
        cout << s << " -> " << g << ": expected " << expected << " vs got " << rotateString(s, g) << "\n";
    return 0;
}
