// #3 Reverse an array
// Approach: two pointers from both ends, swap and move inward until they meet.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

void reverseArray(vector<int>& arr) {
    int l = 0, r = (int)arr.size() - 1;   // int, so an empty array gives r = -1 safely
    while (l < r) swap(arr[l++], arr[r--]);
}

string show(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += to_string(v[i]) + (i + 1 < v.size() ? ", " : "");
    return s + "]";
}

int main() {
    vector<pair<vector<int>, vector<int>>> tests = {
        {{1, 2, 3, 4, 5}, {5, 4, 3, 2, 1}},
        {{10, 20, 30, 40}, {40, 30, 20, 10}},
        {{7}, {7}},
    };
    for (auto& [arr, expected] : tests) {
        reverseArray(arr);
        cout << "expected " << show(expected) << " vs got " << show(arr) << '\n';
    }
}
