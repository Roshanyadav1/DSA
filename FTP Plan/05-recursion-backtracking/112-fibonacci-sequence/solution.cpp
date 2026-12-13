// #112 Fibonacci sequence
// Approach: recursion + memoization (each F(k) computed once); iterative O(1)-space version too.
// Time: O(n)   Space: O(n) memo + stack
#include <bits/stdc++.h>
using namespace std;

long long fibMemo(int n, vector<long long>& memo) {
    if (n < 2) return n;                    // F(0)=0, F(1)=1
    if (memo[n] != -1) return memo[n];      // already computed
    return memo[n] = fibMemo(n - 1, memo) + fibMemo(n - 2, memo);
}

long long fibIter(int n) {
    long long a = 0, b = 1;                 // a = F(i), b = F(i+1)
    for (int i = 0; i < n; i++) {
        long long c = a + b;
        a = b;
        b = c;
    }
    return a;
}

int main() {
    int n = 7;
    cout << "First " << n + 1 << " terms: ";
    for (int i = 0; i <= n; i++) cout << fibIter(i) << ' ';
    cout << "\n";

    vector<pair<int, long long>> tests = {{7, 13}, {0, 0}, {1, 1}, {10, 55}, {50, 12586269025LL}};
    for (auto [k, expected] : tests) {
        vector<long long> memo(k + 1, -1);
        cout << "F(" << k << "): expected " << expected << " vs got " << fibMemo(k, memo)
             << " (iterative " << fibIter(k) << ")\n";
    }
    return 0;
}
