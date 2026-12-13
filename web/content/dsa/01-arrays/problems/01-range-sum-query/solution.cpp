// Problem : Range Sum Query - Immutable (LeetCode 303)
// Approach: Prefix sums. pre[i] = sum of nums[0..i-1]; sum(l..r) = pre[r+1] - pre[l].
// Time    : O(n) build, O(1) per query
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

class NumArray {
    vector<long long> pre;   // n+1 entries; pre[0] = 0 removes the left==0 special case
public:
    NumArray(vector<int>& nums) : pre(nums.size() + 1, 0) {
        for (int i = 0; i < (int)nums.size(); i++)
            pre[i + 1] = pre[i] + nums[i];   // running total
    }

    int sumRange(int left, int right) {
        // everything up to `right` minus everything before `left`
        return (int)(pre[right + 1] - pre[left]);
    }
};

int main() {
    vector<int> nums = {-2, 0, 3, -5, 2, -1};
    NumArray na(nums);
    cout << "sumRange(0, 2) = " << na.sumRange(0, 2) << "  (expected 1)\n";
    cout << "sumRange(2, 5) = " << na.sumRange(2, 5) << "  (expected -1)\n";
    cout << "sumRange(0, 5) = " << na.sumRange(0, 5) << "  (expected -3)\n";

    vector<int> one = {5};
    NumArray nb(one);
    cout << "sumRange(0, 0) = " << nb.sumRange(0, 0) << "  (expected 5)\n";
    return 0;
}
