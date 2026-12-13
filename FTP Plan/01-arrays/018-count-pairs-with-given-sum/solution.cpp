// #18 Count pairs with given sum
// Approach: one pass with a frequency map; each element pairs with all earlier copies of k - x.
// Time: O(n) average   Space: O(n)
#include <bits/stdc++.h>
using namespace std;

long long countPairs(const vector<int>& arr, int k) {
    unordered_map<long long, long long> freq;  // value -> how many times seen so far
    long long count = 0;
    for (int x : arr) {
        auto it = freq.find((long long)k - x);
        if (it != freq.end()) count += it->second;  // pair x with every earlier partner
        freq[x]++;                                  // insert after the lookup: no self-pairs
    }
    return count;
}

int main() {
    vector<tuple<vector<int>, int, long long>> tests = {
        {{1, 5, 7, -1, 5}, 6, 3},
        {{1, 1, 1, 1}, 2, 6},
        {{10, 12, 10, 15, -1}, 125, 0},
    };
    for (auto& [arr, k, expected] : tests)
        cout << "expected " << expected << " vs got " << countPairs(arr, k) << '\n';
}
