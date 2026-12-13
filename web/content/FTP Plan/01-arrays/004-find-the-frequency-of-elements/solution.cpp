// #4 Find the frequency of elements
// Approach: count with an unordered_map, then a second pass over the array to emit
//           (value, count) pairs in first-appearance order.
// Time: O(n) average   Space: O(d) for d distinct values
#include <bits/stdc++.h>
using namespace std;

vector<pair<int, int>> frequencies(const vector<int>& arr) {
    unordered_map<int, int> cnt;
    for (int x : arr) cnt[x]++;
    vector<pair<int, int>> out;
    for (int x : arr) {
        if (cnt[x] > 0) {                 // first time we meet x in this pass
            out.push_back({x, cnt[x]});
            cnt[x] = 0;                   // mark as emitted so duplicates are skipped
        }
    }
    return out;
}

string show(const vector<pair<int, int>>& v) {
    string s;
    for (auto& [x, c] : v) s += to_string(x) + "->" + to_string(c) + " ";
    return s;
}

int main() {
    vector<pair<vector<int>, vector<pair<int, int>>>> tests = {
        {{10, 20, 20, 10, 10, 20, 5, 20}, {{10, 3}, {20, 4}, {5, 1}}},
        {{1, 1, 1}, {{1, 3}}},
        {{-2, 3, -2}, {{-2, 2}, {3, 1}}},
    };
    for (auto& [arr, expected] : tests)
        cout << "expected " << show(expected) << "vs got " << show(frequencies(arr)) << '\n';
}
