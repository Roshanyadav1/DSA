// #116 Tower of Hanoi
// Approach: move n-1 disks to helper, move disk n to target, move n-1 disks from helper to target.
// Time: O(2^n) (exactly 2^n - 1 moves)   Space: O(n) recursion depth
#include <bits/stdc++.h>
using namespace std;

long long hanoi(int n, char from, char to, char via, bool print) {
    if (n == 0) return 0;                                  // nothing to move
    long long moves = hanoi(n - 1, from, via, to, print);  // clear the way: n-1 disks onto helper
    if (print) cout << "  Move disk " << n << " from " << from << " to " << to << "\n";
    moves++;
    moves += hanoi(n - 1, via, to, from, print);           // stack n-1 disks back on top of disk n
    return moves;
}

int main() {
    for (int n : {2, 3}) {
        cout << "n = " << n << ":\n";
        long long got = hanoi(n, 'A', 'C', 'B', true);
        cout << "  Total moves: expected " << ((1LL << n) - 1) << " vs got " << got << "\n";
    }
    int n = 10;  // count only, no printing
    cout << "n = " << n << ": expected " << ((1LL << n) - 1) << " vs got " << hanoi(n, 'A', 'C', 'B', false) << "\n";
    return 0;
}
