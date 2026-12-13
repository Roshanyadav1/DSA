// #36 Range sum query (Prefix/Suffix)
// Approach: precompute prefix sums pre[i] = sum(nums[0..i-1]) and suffix sums suf[i] = sum(nums[i..n-1]).
//           sum(l, r) = pre[r+1] - pre[l] = suf[l] - suf[r+1].
// Time: O(n) build, O(1) per query   Space: O(n)
#include <bits/stdc++.h>
using namespace std;

class NumArray {
    vector<long long> pre, suf;
public:
    explicit NumArray(const vector<int>& nums) : pre(nums.size() + 1, 0), suf(nums.size() + 1, 0) {
        int n = nums.size();
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + nums[i];     // leading 0 avoids l == 0 branch
        for (int i = n - 1; i >= 0; i--) suf[i] = suf[i + 1] + nums[i]; // trailing 0 avoids r == n-1 branch
    }
    long long sumRange(int l, int r) const { return pre[r + 1] - pre[l]; }
    long long sumRangeSuffix(int l, int r) const { return suf[l] - suf[r + 1]; }
};

int main() {
    NumArray na({-2, 0, 3, -5, 2, -1});
    vector<tuple<int, int, long long>> queries = {{0, 2, 1}, {2, 5, -1}, {0, 5, -3}, {3, 3, -5}};
    for (auto& [l, r, expected] : queries)
        cout << "sumRange(" << l << ", " << r << "): expected " << expected << " vs got "
             << na.sumRange(l, r) << " (suffix: " << na.sumRangeSuffix(l, r) << ")\n";
    return 0;
}
