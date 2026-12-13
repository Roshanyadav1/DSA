// #117 Nth term of recursive sequence
// F(n) = 1 + (2*3) + (4*5*6) + (7*8*9*10) + ... (n groups), mod 1e9+7.
// Approach: recurse over groups carrying (group size i, first number start); next start = start + i.
// Time: O(n^2)   Space: O(n) recursion depth
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7;

long long solve(int i, long long start, int n) {
    if (i > n) return 0;                            // all n groups summed
    long long prod = 1;
    for (long long k = start; k < start + i; k++)   // group i holds i consecutive numbers
        prod = prod * (k % MOD) % MOD;              // mod after every multiply
    return (prod + solve(i + 1, start + i, n)) % MOD;
}

long long sequence(int n) { return solve(1, 1, n); }

int main() {
    vector<pair<int, long long>> tests = {{5, 365527}, {1, 1}, {3, 127}, {7, 6006997207LL % MOD}};
    for (auto [n, expected] : tests)
        cout << "n = " << n << ": expected " << expected << " vs got " << sequence(n) << "\n";
    return 0;
}
