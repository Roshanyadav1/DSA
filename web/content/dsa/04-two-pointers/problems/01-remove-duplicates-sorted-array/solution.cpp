// Problem : Remove Duplicates from Sorted Array (LeetCode 26)
// Approach: Read/write pointers — keep nums[r] when it differs from the last kept value.
// Time    : O(n)
// Space   : O(1)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        int w = 1;                                   // nums[0] is always unique
        for (int r = 1; r < (int)nums.size(); r++) {
            if (nums[r] != nums[w - 1])              // differs from last kept -> new value
                nums[w++] = nums[r];
        }
        return w;                                    // count of unique values
    }

    // Generalisation: keep at most k copies of each value (k = 2 is LeetCode 80).
    int removeDuplicatesAtMostK(vector<int>& nums, int k) {
        int w = 0;
        for (int x : nums)
            if (w < k || x != nums[w - k])           // fewer than k copies of x kept so far
                nums[w++] = x;
        return w;
    }
};

void printPrefix(const vector<int>& v, int k) {
    cout << '[';
    for (int i = 0; i < k; i++) cout << v[i] << (i + 1 < k ? ", " : "");
    cout << ']';
}

int main() {
    Solution sol;
    vector<pair<vector<int>, string>> tests = {
        {{1, 1, 2}, "2 [1, 2]"},
        {{0, 0, 1, 1, 1, 2, 2, 3, 3, 4}, "5 [0, 1, 2, 3, 4]"},
        {{7}, "1 [7]"},
    };
    for (auto& [nums, expected] : tests) {
        int k = sol.removeDuplicates(nums);
        cout << k << ' '; printPrefix(nums, k);
        cout << "  expected " << expected << '\n';
    }
    vector<int> a = {1, 1, 1, 2, 2, 3};
    int k = sol.removeDuplicatesAtMostK(a, 2);
    cout << "at most 2: " << k << ' '; printPrefix(a, k);
    cout << "  expected 5 [1, 1, 2, 2, 3]\n";
    return 0;
}
