// #123 Subset sum problem
// Approach: take/skip recursion on (index, remaining sum) with memoization; then rebuild one subset.
// Time: O(n * sum)   Space: O(n * sum) memo + O(n) recursion
#include <bits/stdc++.h>
using namespace std;

class SubsetSum {
    vector<int> a;
    vector<vector<int>> memo;   // -1 unknown, 0 false, 1 true

    bool can(int i, int rem) {
        if (rem == 0) return true;                  // empty remainder: done
        if (i == (int)a.size()) return false;       // no elements left
        int& m = memo[i][rem];
        if (m != -1) return m;
        bool take = a[i] <= rem && can(i + 1, rem - a[i]);
        bool skip = can(i + 1, rem);
        return m = (take || skip);
    }

public:
    // returns whether sum is reachable; fills `picked` with one valid subset
    bool solve(const vector<int>& arr, int sum, vector<int>& picked) {
        a = arr;
        memo.assign(a.size() + 1, vector<int>(sum + 1, -1));
        picked.clear();
        if (!can(0, sum)) return false;
        int rem = sum;
        for (int i = 0; i < (int)a.size() && rem > 0; i++) {
            if (a[i] <= rem && can(i + 1, rem - a[i])) {   // taking a[i] still leads to a solution
                picked.push_back(a[i]);
                rem -= a[i];
            }
        }
        return true;
    }
};

int main() {
    vector<int> arr = {3, 34, 4, 12, 5, 2};
    SubsetSum s;
    cout << boolalpha;
    for (auto [sum, expected] : vector<pair<int, bool>>{{9, true}, {30, false}, {0, true}, {60, true}}) {
        vector<int> picked;
        bool got = s.solve(arr, sum, picked);
        cout << "sum = " << sum << ": expected " << expected << " vs got " << got;
        if (got) {
            cout << "  subset {";
            for (size_t i = 0; i < picked.size(); i++) cout << (i ? ", " : "") << picked[i];
            cout << "}";
        }
        cout << "\n";
    }
    return 0;
}
