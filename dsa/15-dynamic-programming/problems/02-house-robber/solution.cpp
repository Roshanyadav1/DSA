/*
 * Problem : House Robber (LeetCode 198)
 * Approach: DP "take or skip".
 *           dp[i] = max money from first i houses = max(dp[i-1], dp[i-2] + nums[i-1])
 *           Versions: memoization, tabulation, O(1) space.
 * Time    : O(n)
 * Space   : O(n) memo / tabulation, O(1) optimised
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // ---------- Memoization (top-down) ----------
    int robMemo(vector<int>& nums) {
        vector<int> memo(nums.size(), -1);           // memo[i] = best using houses 0..i
        return helper((int)nums.size() - 1, nums, memo);
    }

    // ---------- Tabulation (bottom-up) ----------
    int robTab(vector<int>& nums) {
        int n = nums.size();
        vector<int> dp(n + 1, 0);                    // dp[i] = best using first i houses
        dp[0] = 0;                                   // no houses -> 0
        dp[1] = nums[0];                             // one house -> rob it
        for (int i = 2; i <= n; i++)
            dp[i] = max(dp[i - 1],                   // skip house i-1
                        dp[i - 2] + nums[i - 1]);    // rob house i-1
        return dp[n];
    }

    // ---------- Space-optimised (submit this) ----------
    int rob(vector<int>& nums) {
        int prev2 = 0, prev1 = 0;                    // dp[i-2], dp[i-1]
        for (int x : nums) {
            int cur = max(prev1, prev2 + x);         // skip vs rob current house
            prev2 = prev1;
            prev1 = cur;
        }
        return prev1;
    }

private:
    int helper(int i, vector<int>& nums, vector<int>& memo) {
        if (i < 0) return 0;                         // ran out of houses
        if (memo[i] != -1) return memo[i];           // cached
        return memo[i] = max(helper(i - 1, nums, memo),            // skip house i
                             helper(i - 2, nums, memo) + nums[i]); // rob house i
    }
};

int main() {
    Solution s;
    vector<pair<vector<int>, int>> tests = {
        {{1, 2, 3, 1}, 4},
        {{2, 7, 9, 3, 1}, 12},
        {{2, 1, 1, 2}, 4},
        {{5}, 5},
    };
    for (auto& [nums, expected] : tests) {
        cout << "nums = [";
        for (size_t i = 0; i < nums.size(); i++) cout << nums[i] << (i + 1 < nums.size() ? ", " : "");
        cout << "] | memo: " << s.robMemo(nums)
             << " | tabulation: " << s.robTab(nums)
             << " | optimised: " << s.rob(nums)
             << " | expected: " << expected << "\n";
    }
    return 0;
}
