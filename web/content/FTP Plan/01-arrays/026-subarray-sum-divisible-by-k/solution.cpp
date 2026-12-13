// #26 Subarray sum divisible by k
// Approach: Prefix sums; two prefixes with the same remainder mod k bound a valid subarray.
//           Count remainders seen so far.
// Time    : O(n)
// Space   : O(k)
#include <bits/stdc++.h>
using namespace std;

long long subarraysDivByK(const vector<int>& nums, int k) {
    vector<long long> cnt(k, 0);
    cnt[0] = 1;                                  // empty prefix has remainder 0
    long long sum = 0, ans = 0;
    for (int x : nums) {
        sum += x;
        int r = (int)(((sum % k) + k) % k);      // C++ % can be negative: normalize to [0, k)
        ans += cnt[r];                           // pair with every earlier equal remainder
        cnt[r]++;
    }
    return ans;
}

int main() {
    struct Test { vector<int> nums; int k; long long expected; };
    vector<Test> tests = {
        {{4, 5, 0, -2, -3, 1}, 5, 7},
        {{5}, 9, 0},
        {{-1, 2, 9}, 2, 2},
    };
    for (auto& t : tests)
        cout << "expected " << t.expected << " vs got " << subarraysDivByK(t.nums, t.k) << '\n';
}
