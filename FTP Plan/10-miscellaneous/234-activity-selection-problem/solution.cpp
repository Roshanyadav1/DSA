// #234 Activity Selection Problem
// Approach: Greedy by earliest finish time. Sort activities by finish; take an activity if it
//           starts strictly after the last chosen one finished (GFG convention).
// Time    : O(n log n)
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

int activitySelection(const vector<int>& start, const vector<int>& finish) {
    vector<pair<int, int>> acts;                       // (finish, start) -> sorts by finish
    for (size_t i = 0; i < start.size(); i++) acts.push_back({finish[i], start[i]});
    sort(acts.begin(), acts.end());
    int count = 0;
    long long lastEnd = LLONG_MIN;
    for (auto& [f, s] : acts) {
        if (s > lastEnd) {                             // no overlap with the last chosen one
            count++;
            lastEnd = f;
        }
    }
    return count;
}

int main() {
    cout << "expected 4 vs got " << activitySelection({1, 3, 0, 5, 8, 5}, {2, 4, 6, 7, 9, 9}) << "\n";
    cout << "expected 1 vs got " << activitySelection({10, 12, 20}, {20, 25, 30}) << "\n";
    cout << "expected 3 vs got " << activitySelection({1, 3, 5}, {2, 4, 6}) << "\n";
    return 0;
}
