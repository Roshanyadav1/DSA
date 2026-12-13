// #235 Minimum Difference Pair
// Approach: Sort; the closest pair must be adjacent in sorted order. One pass over adjacent
//           gaps keeps the best gap and the list of pairs achieving it (reset on a new best).
// Time    : O(n log n)
// Space   : O(1) extra besides the output
#include <bits/stdc++.h>
using namespace std;

pair<long long, vector<pair<int, int>>> minDiffPairs(vector<int> arr) {
    sort(arr.begin(), arr.end());
    long long best = LLONG_MAX;
    vector<pair<int, int>> pairs;
    for (size_t i = 0; i + 1 < arr.size(); i++) {
        long long gap = (long long)arr[i + 1] - arr[i];   // long long: avoid overflow
        if (gap < best) { best = gap; pairs.clear(); }     // new best -> restart list
        if (gap == best) pairs.push_back({arr[i], arr[i + 1]});
    }
    return {best, pairs};
}

string show(const vector<pair<int, int>>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++)
        s += (i ? "," : "") + string("[") + to_string(v[i].first) + "," + to_string(v[i].second) + "]";
    return s + "]";
}

int main() {
    auto r1 = minDiffPairs({2, 4, 5, 9, 7});
    cout << "expected 1 [[4,5]] vs got " << r1.first << " " << show(r1.second) << "\n";
    auto r2 = minDiffPairs({4, 2, 1, 3});
    cout << "expected 1 [[1,2],[2,3],[3,4]] vs got " << r2.first << " " << show(r2.second) << "\n";
    auto r3 = minDiffPairs({3, 8, -10, 23, 19, -4, -14, 27});
    cout << "expected 4 [[-14,-10],[19,23],[23,27]] vs got " << r3.first << " " << show(r3.second) << "\n";
    return 0;
}
