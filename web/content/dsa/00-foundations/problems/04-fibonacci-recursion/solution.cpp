// Problem : Fibonacci Number (LeetCode 509)
// Approach: 1) naive recursion O(2^n)  2) memoised recursion O(n)  3) bottom-up O(n), O(1) space
// Time    : O(n) for the optimal versions
// Space   : O(1) for bottom-up
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // 1) Straight from the definition — exponential, for learning only.
    long long fibNaive(int n) {
        if (n <= 1) return n;                       // base cases F(0)=0, F(1)=1
        return fibNaive(n - 1) + fibNaive(n - 2);   // two branches -> ~2^n calls
    }

    // 2) Top-down memoisation — each n is solved once.
    long long fibMemo(int n, vector<long long>& memo) {
        if (n <= 1) return n;
        if (memo[n] != -1) return memo[n];          // already computed -> O(1)
        return memo[n] = fibMemo(n - 1, memo) + fibMemo(n - 2, memo);
    }

    // 3) Bottom-up with two rolling variables — the interview answer.
    long long fib(int n) {
        if (n < 2) return n;
        long long prev2 = 0, prev1 = 1;             // F(i-2), F(i-1)
        for (int i = 2; i <= n; i++) {
            long long cur = prev1 + prev2;          // F(i)
            prev2 = prev1;                          // slide the window forward
            prev1 = cur;
        }
        return prev1;
    }
};

int main() {
    Solution sol;
    for (int n : {0, 1, 2, 4, 10, 30}) {
        vector<long long> memo(n + 1, -1);
        cout << "n=" << n
             << "  naive=" << sol.fibNaive(n)
             << "  memo=" << sol.fibMemo(n, memo)
             << "  bottomUp=" << sol.fib(n) << '\n';
    }
    // expected: 0, 1, 1, 3, 55, 832040
    cout << "fib(90) = " << sol.fib(90) << "  (expected 2880067194370816120)\n";
    return 0;
}
