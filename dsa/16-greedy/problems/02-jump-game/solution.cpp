/*
 * Problem : Jump Game (LeetCode 55)
 * Approach: Greedy farthest reach. Reachable indices always form a prefix [0, far];
 *           extend far with i + nums[i]; fail if we ever stand beyond far.
 * Time    : O(n)
 * Space   : O(1)
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool canJump(vector<int>& nums) {
        int n = nums.size();
        int far = 0;                              // farthest index reachable so far
        for (int i = 0; i < n; i++) {
            if (i > far) return false;            // index i cannot be reached
            far = max(far, i + nums[i]);          // jumping from i extends coverage
            if (far >= n - 1) return true;        // last index already covered
        }
        return true;
    }

    // Bonus: Jump Game II (minimum jumps), BFS-by-levels greedy
    int minJumps(vector<int>& nums) {
        int jumps = 0, curEnd = 0, far = 0;
        for (int i = 0; i + 1 < (int)nums.size(); i++) {
            far = max(far, i + nums[i]);          // best reach from current level
            if (i == curEnd) {                    // finished scanning this level
                jumps++;
                curEnd = far;                     // next level ends at far
            }
        }
        return jumps;
    }
};

int main() {
    Solution s;
    vector<pair<vector<int>, bool>> tests = {
        {{2, 3, 1, 1, 4}, true},
        {{3, 2, 1, 0, 4}, false},
        {{0}, true},
        {{2, 0, 0}, true},
        {{1, 0, 1}, false},
    };
    cout << boolalpha;
    for (auto& [nums, expected] : tests) {
        cout << "nums = [";
        for (size_t i = 0; i < nums.size(); i++) cout << nums[i] << (i + 1 < nums.size() ? ", " : "");
        cout << "] -> " << s.canJump(nums) << " (expected " << expected << ")\n";
    }
    vector<int> j2 = {2, 3, 1, 1, 4};
    cout << "Jump Game II on [2, 3, 1, 1, 4] -> " << s.minJumps(j2) << " jumps (expected 2)\n";
    return 0;
}
