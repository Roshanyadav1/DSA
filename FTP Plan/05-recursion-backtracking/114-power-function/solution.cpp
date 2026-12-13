// #114 Power function (x^n)
// Approach: fast exponentiation. x^N = (x^(N/2))^2, times x if N is odd. Negative n -> use 1/x.
// Time: O(log n)   Space: O(log n) recursion stack
#include <bits/stdc++.h>
using namespace std;

double fastPow(double x, long long N) {
    if (N == 0) return 1.0;
    double half = fastPow(x, N / 2);        // compute the half power only ONCE
    return (N % 2 == 0) ? half * half : half * half * x;
}

double myPow(double x, int n) {
    long long N = n;                        // widen first: -INT_MIN overflows int
    if (N < 0) {
        x = 1 / x;
        N = -N;
    }
    return fastPow(x, N);
}

int main() {
    struct Test { double x; int n; double expected; };
    vector<Test> tests = {{2.0, 10, 1024.0}, {2.0, -2, 0.25}, {2.1, 3, 9.261}, {5.0, 0, 1.0}, {1.0, INT_MIN, 1.0}};
    cout << fixed << setprecision(5);
    for (auto& t : tests)
        cout << t.x << "^" << t.n << ": expected " << t.expected << " vs got " << myPow(t.x, t.n) << "\n";
    return 0;
}
