/*
 * Problem : Longest Increasing Subsequence (LeetCode 300)
 * Approach: 1) Memoization on (i, prev)        O(n^2) time, O(n^2) space
 *           2) Tabulation dp[i] = LIS ending at i  O(n^2) time, O(n) space
 *           3) Tails array + binary search    O(n log n) time, O(n) space
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // ---------- Memoization (take / skip with previous index) ----------
    int lisMemo(vector<int>& nums) {
        int n = nums.size();
        // memo[i][prev + 1]: prev = -1 (nothing taken) is stored in column 0
        vector<vector<int>> memo(n, vector<int>(n + 1, -1));
        return helper(0, -1, nums, memo);
    }

    // ---------- Tabulation O(n^2) ----------
    int lisTab(vector<int>& nums) {
        int n = nums.size(), best = 0;
        vector<int> dp(n, 1);                         // each element alone has length 1
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++)
                if (nums[j] < nums[i])                // nums[i] can extend LIS ending at j
                    dp[i] = max(dp[i], dp[j] + 1);
            best = max(best, dp[i]);                  // LIS may end anywhere
        }
        return best;
    }

    // ---------- O(n log n) tails (submit this) ----------
    int lengthOfLIS(vector<int>& nums) {
        vector<int> tails;                            // tails[k] = smallest tail of length k+1
        for (int x : nums) {
            auto it = lower_bound(tails.begin(), tails.end(), x); // first tail >= x
            if (it == tails.end()) tails.push_back(x); // x extends the longest one
            else *it = x;                              // smaller tail for same length
        }
        return tails.size();
    }

private:
    int helper(int i, int prev, vector<int>& nums, vector<vector<int>>& memo) {
        if (i == (int)nums.size()) return 0;          // no elements left
        int& res = memo[i][prev + 1];                 // reference into the cache
        if (res != -1) return res;
        int skip = helper(i + 1, prev, nums, memo);   // don't use nums[i]
        int take = 0;
        if (prev == -1 || nums[i] > nums[prev])       // keeps it strictly increasing
            take = 1 + helper(i + 1, i, nums, memo);
        return res = max(skip, take);
    }
};

int main() {
    Solution s;
    vector<pair<vector<int>, int>> tests = {
        {{10, 9, 2, 5, 3, 7, 101, 18}, 4},
        {{0, 1, 0, 3, 2, 3}, 4},
        {{7, 7, 7, 7}, 1},
        {{5}, 1},
    };
    for (auto& [nums, expected] : tests) {
        cout << "nums = [";
        for (size_t i = 0; i < nums.size(); i++) cout << nums[i] << (i + 1 < nums.size() ? ", " : "");
        cout << "] | memo: " << s.lisMemo(nums)
             << " | tabulation: " << s.lisTab(nums)
             << " | n log n: " << s.lengthOfLIS(nums)
             << " | expected: " << expected << "\n";
    }
    return 0;
}
