// Problem : Reverse Integer (LeetCode 7)
// Approach: Pop digits with % and /, push into rev; check overflow BEFORE rev*10+digit.
// Time    : O(log10 |x|)   (<= 10 iterations for 32-bit ints)
// Space   : O(1)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int reverse(int x) {
        int rev = 0;
        while (x != 0) {
            int digit = x % 10;   // C++ keeps the sign: -123 % 10 == -3
            x /= 10;              // truncates toward zero

            // Would rev * 10 + digit exceed INT_MAX (2147483647)?
            if (rev > INT_MAX / 10 || (rev == INT_MAX / 10 && digit > 7)) return 0;
            // Would rev * 10 + digit go below INT_MIN (-2147483648)?
            if (rev < INT_MIN / 10 || (rev == INT_MIN / 10 && digit < -8)) return 0;

            rev = rev * 10 + digit;   // safe now
        }
        return rev;
    }
};

int main() {
    Solution sol;
    vector<pair<int,int>> tests = {
        {123, 321}, {-120, -21}, {1534236469, 0}, {0, 0}, {INT_MIN, 0}, {-2147483412, -2143847412}
    };
    for (auto [x, expected] : tests) {
        cout << "reverse(" << x << ") = " << sol.reverse(x)
             << "  (expected " << expected << ")\n";
    }
    return 0;
}
