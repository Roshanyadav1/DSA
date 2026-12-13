// #21 Find duplicate number (fast-slow pointer)
// Approach: Treat i -> nums[i] as a linked list. The duplicate value is the entrance of the
//           cycle; find it with Floyd's tortoise and hare.
// Time    : O(n)
// Space   : O(1)
#include <bits/stdc++.h>
using namespace std;

int findDuplicate(const vector<int>& nums) {
    int slow = nums[0], fast = nums[nums[0]];
    while (slow != fast) {          // phase 1: meet somewhere inside the cycle
        slow = nums[slow];
        fast = nums[nums[fast]];
    }
    slow = 0;                       // phase 2: start-to-entrance == meet-to-entrance (mod cycle)
    while (slow != fast) {
        slow = nums[slow];
        fast = nums[fast];
    }
    return slow;                    // cycle entrance = duplicated value
}

int main() {
    vector<pair<vector<int>, int>> tests = {
        {{1, 3, 4, 2, 2}, 2},
        {{3, 1, 3, 4, 2}, 3},
        {{2, 2, 2, 2, 2}, 2},
        {{1, 1}, 1},
    };
    for (auto& [nums, expected] : tests)
        cout << "expected " << expected << " vs got " << findDuplicate(nums) << '\n';
}
