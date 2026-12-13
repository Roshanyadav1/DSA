// #47 Find the frequency of characters
// Approach: 256-slot counting array indexed by the character; scan slots in ASCII order.
// Time: O(n)   Space: O(1) (fixed 256 counters)
#include <bits/stdc++.h>
using namespace std;

vector<pair<char, int>> charFrequency(const string& s) {
    int freq[256] = {0};
    for (char c : s) freq[(unsigned char)c]++;   // unsigned cast keeps the index in 0..255
    vector<pair<char, int>> result;
    for (int c = 0; c < 256; c++)
        if (freq[c] > 0) result.push_back({(char)c, freq[c]});
    return result;
}

string format(const vector<pair<char, int>>& v) {
    string out;
    for (auto& [c, f] : v) {
        if (!out.empty()) out += ", ";
        out += (c == ' ' ? string("' '") : string(1, c)) + ": " + to_string(f);
    }
    return out;
}

int main() {
    vector<pair<string, string>> tests = {
        {"banana", "a: 3, b: 1, n: 2"},
        {"hello world", "' ': 1, d: 1, e: 1, h: 1, l: 3, o: 2, r: 1, w: 1"}};
    for (auto& [s, expected] : tests)
        cout << "\"" << s << "\":\n  expected " << expected << "\n  got      " << format(charFrequency(s))
             << "\n";
    return 0;
}
