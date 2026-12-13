// #237 Josephus Problem
// Approach: Recurrence J(1) = 0, J(m) = (J(m-1) + k) % m (0-indexed survivor). After one person
//           leaves, the problem is the same with m-1 people relabelled k places ahead.
//           A queue simulation is included to verify the formula.
// Time    : O(n) (formula), O(n*k) (simulation)
// Space   : O(1) (formula)
#include <bits/stdc++.h>
using namespace std;

int josephus(int n, int k) {
    int res = 0;                          // survivor index when 1 person remains
    for (int m = 2; m <= n; m++) res = (res + k) % m;   // grow the circle back to n
    return res + 1;                       // convert to 1-indexed
}

int simulate(int n, int k) {
    queue<int> q;
    for (int i = 1; i <= n; i++) q.push(i);
    while (q.size() > 1) {
        for (int i = 0; i < k - 1; i++) { q.push(q.front()); q.pop(); }  // skip k-1 people
        q.pop();                                                        // eliminate k-th
    }
    return q.front();
}

int main() {
    cout << "n=5, k=2: expected 3 vs got " << josephus(5, 2) << "\n";
    cout << "n=6, k=5: expected 1 vs got " << josephus(6, 5) << "\n";
    cout << "n=7, k=3: expected " << simulate(7, 3) << " (simulation) vs got " << josephus(7, 3) << "\n";
    return 0;
}
