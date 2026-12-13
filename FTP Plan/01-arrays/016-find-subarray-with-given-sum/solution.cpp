// #16 Find subarray with given sum
// Approach: variable sliding window (valid because all values are non-negative).
//           Grow the window on the right and shrink it from the left while the sum is too big.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

vector<int> subarraySum(const vector<int>& arr, long long s) {
    long long sum = 0;
    int l = 0;
    for (int r = 0; r < (int)arr.size(); r++) {
        sum += arr[r];
        while (sum > s && l <= r) sum -= arr[l++];    // too big, so shrink from the left
        if (sum == s && l <= r) return {l, r};        // l <= r rejects an empty window
    }
    return {-1};
}

string str(const vector<int>& v) {
    string out = "[";
    for (size_t i = 0; i < v.size(); i++) out += to_string(v[i]) + (i + 1 < v.size() ? "," : "");
    return out + "]";
}

int main() {
    vector<tuple<vector<int>, long long, vector<int>>> tests = {
        {{1, 2, 3, 7, 5}, 12, {1, 3}},
        {{1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 15, {0, 4}},
        {{1, 2, 3, 4}, 0, {-1}},
        {{5, 0, 3}, 0, {1, 1}},
    };
    for (auto& [arr, s, expected] : tests)
        cout << "expected " << str(expected) << " vs got " << str(subarraySum(arr, s)) << '\n';
}
