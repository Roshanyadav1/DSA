// Problem : Count Digits (plus GFG variant: digits that evenly divide n)
// Approach: Repeatedly strip the last digit with n % 10 and n / 10.
// Time    : O(log10 n)  -- one iteration per digit
// Space   : O(1)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Total number of digits in n (n >= 0).
    int countDigits(long long n) {
        if (n == 0) return 1;          // special case: "0" has one digit
        int count = 0;
        while (n > 0) {
            count++;                   // we are about to remove one digit
            n /= 10;                   // integer division drops the last digit
        }
        return count;
    }

    // GFG variant: how many digits of n divide n exactly.
    int evenlyDivides(int n) {
        int count = 0;
        int x = n;                     // work on a copy; we still need n for the % check
        while (x > 0) {
            int d = x % 10;            // last digit
            if (d != 0 && n % d == 0)  // skip 0 to avoid division by zero
                count++;
            x /= 10;
        }
        return count;
    }
};

int main() {
    Solution sol;
    cout << "countDigits(12345) = " << sol.countDigits(12345) << "  (expected 5)\n";
    cout << "countDigits(0)     = " << sol.countDigits(0) << "  (expected 1)\n";
    cout << "countDigits(1000000000000) = " << sol.countDigits(1000000000000LL) << "  (expected 13)\n";
    cout << "evenlyDivides(2446) = " << sol.evenlyDivides(2446) << "  (expected 1)\n";
    cout << "evenlyDivides(12)   = " << sol.evenlyDivides(12) << "  (expected 2)\n";
    return 0;
}
