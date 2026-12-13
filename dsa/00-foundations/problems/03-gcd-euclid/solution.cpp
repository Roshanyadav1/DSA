// Problem : GCD & LCM of two numbers (Euclidean algorithm)
// Approach: gcd(a, b) = gcd(b, a % b), gcd(a, 0) = a. lcm = a / gcd * b.
// Time    : O(log min(a, b))
// Space   : O(1) iterative, O(log min(a, b)) recursive
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long gcd(long long a, long long b) {
        while (b != 0) {
            long long r = a % b;   // remainder is strictly smaller than b
            a = b;                 // shift the pair: (a, b) -> (b, a % b)
            b = r;
        }
        return a;                  // gcd(a, 0) = a
    }

    long long gcdRecursive(long long a, long long b) {
        return b == 0 ? a : gcdRecursive(b, a % b);
    }

    long long lcm(long long a, long long b) {
        if (a == 0 || b == 0) return 0;
        return a / gcd(a, b) * b;  // divide FIRST to keep the intermediate small
    }
};

int main() {
    Solution sol;
    cout << "gcd(48, 18) = " << sol.gcd(48, 18) << "  (expected 6)\n";
    cout << "lcm(48, 18) = " << sol.lcm(48, 18) << "  (expected 144)\n";
    cout << "gcd(7, 13)  = " << sol.gcd(7, 13) << "  (expected 1)\n";
    cout << "lcm(7, 13)  = " << sol.lcm(7, 13) << "  (expected 91)\n";
    cout << "gcd(0, 5)   = " << sol.gcd(0, 5) << "  (expected 5)\n";
    cout << "gcdRecursive(1071, 462) = " << sol.gcdRecursive(1071, 462) << "  (expected 21)\n";
    cout << "lcm(1000000000, 999999999) = " << sol.lcm(1000000000, 999999999)
         << "  (expected 999999999000000000)\n";
    cout << "std::gcd(48, 18) = " << std::gcd(48, 18) << "  (C++17 built-in)\n";
    return 0;
}
