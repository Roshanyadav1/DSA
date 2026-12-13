// #41 Reverse a string
// Approach: two pointers from both ends, swap and move inward.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

void reverseString(string& s) {
    int l = 0, r = (int)s.size() - 1;   // int cast avoids size_t underflow on ""
    while (l < r) {
        swap(s[l], s[r]);
        l++;
        r--;
    }
}

int main() {
    vector<pair<string, string>> tests = {
        {"hello", "olleh"}, {"Hannah", "hannaH"}, {"", ""}, {"a", "a"}};
    for (auto& [in, expected] : tests) {
        string s = in;
        reverseString(s);
        cout << "\"" << in << "\": expected \"" << expected << "\" vs got \"" << s << "\"\n";
    }
    return 0;
}
