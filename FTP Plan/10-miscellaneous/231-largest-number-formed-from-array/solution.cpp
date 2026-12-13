// #231 Largest Number formed from Array
// Approach: Greedy custom sort. Put a before b iff a+b > b+a (as strings), then concatenate.
//           If the biggest piece is "0", every number is 0 -> answer "0".
// Time    : O(n log n * k), k = max digits
// Space   : O(n * k)
#include <bits/stdc++.h>
using namespace std;

string largestNumber(const vector<int>& nums) {
    vector<string> s;
    for (int x : nums) s.push_back(to_string(x));
    // strict comparator: which concatenation order is bigger?
    sort(s.begin(), s.end(), [](const string& a, const string& b) { return a + b > b + a; });
    if (s.empty() || s[0] == "0") return "0";      // all zeros -> avoid "000"
    string res;
    for (auto& t : s) res += t;
    return res;
}

int main() {
    vector<pair<vector<int>, string>> tests = {
        {{3, 30, 34, 5, 9}, "9534330"},
        {{10, 2}, "210"},
        {{0, 0}, "0"},
        {{121, 12}, "12121"},
    };
    for (auto& [nums, exp] : tests)
        cout << "expected " << exp << " vs got " << largestNumber(nums) << "\n";
    return 0;
}
