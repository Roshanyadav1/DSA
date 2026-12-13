// #113 Sum of digits
// Approach: sum(n) = n%10 + sum(n/10), base case sum(0) = 0.
// Time: O(log10 n)   Space: O(log10 n) recursion stack
#include <bits/stdc++.h>
using namespace std;

int digitSum(long long n) {
    if (n == 0) return 0;                   // no digits left
    return n % 10 + digitSum(n / 10);       // last digit + sum of the rest
}

int main() {
    vector<pair<long long, int>> tests = {{12345, 15}, {9005, 14}, {0, 0}, {7, 7}, {999999999999999999LL, 162}};
    for (auto [n, expected] : tests)
        cout << "n = " << n << ": expected " << expected << " vs got " << digitSum(n) << "\n";
    return 0;
}
