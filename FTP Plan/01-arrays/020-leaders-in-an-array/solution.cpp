// #20 Leaders in an array
// Approach: scan right to left keeping the max seen so far; arr[i] >= maxRight means a leader.
// Time: O(n)   Space: O(1) extra (besides the output)
#include <bits/stdc++.h>
using namespace std;

vector<int> leaders(const vector<int>& arr) {
    vector<int> res;
    int maxRight = INT_MIN;
    for (int i = (int)arr.size() - 1; i >= 0; i--) {
        if (arr[i] >= maxRight) {             // at least everything to its right
            res.push_back(arr[i]);
            maxRight = arr[i];
        }
    }
    reverse(res.begin(), res.end());          // they were collected right to left
    return res;
}

string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += to_string(v[i]) + (i + 1 < v.size() ? "," : "");
    return s + "]";
}

int main() {
    vector<pair<vector<int>, vector<int>>> tests = {
        {{16, 17, 4, 3, 5, 2}, {17, 5, 2}},
        {{10, 4, 2, 4, 1}, {10, 4, 4, 1}},
        {{1, 2, 3}, {3}},
    };
    for (auto& [arr, expected] : tests)
        cout << "expected " << str(expected) << " vs got " << str(leaders(arr)) << '\n';
}
