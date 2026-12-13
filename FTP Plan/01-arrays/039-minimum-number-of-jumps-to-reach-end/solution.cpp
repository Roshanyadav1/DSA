// #39 Minimum number of jumps to reach end
// Approach: greedy BFS by levels. [.., curEnd] is reachable with `jumps` jumps; `farthest` is the
//           reach of the next level. Finishing a level forces a jump. Return -1 if stuck.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

int minJumps(const vector<int>& arr) {
    int n = arr.size();
    if (n <= 1) return 0;                       // already at the end
    int jumps = 0, curEnd = 0, farthest = 0;
    for (int i = 0; i < n - 1; i++) {           // never need to jump from the last index
        farthest = max(farthest, i + arr[i]);
        if (i == curEnd) {                      // end of the current level: must jump
            if (farthest <= i) return -1;       // next level can't move forward
            jumps++;
            curEnd = farthest;
            if (curEnd >= n - 1) break;         // last index reached
        }
    }
    return jumps;
}

int main() {
    vector<pair<vector<int>, int>> tests = {
        {{2, 3, 1, 1, 4}, 2},
        {{1, 0, 3}, -1},
        {{1, 3, 5, 8, 9, 2, 6, 7, 6, 8, 9}, 3},
        {{0}, 0},
    };
    for (auto& [arr, expected] : tests)
        cout << "expected " << expected << " vs got " << minJumps(arr) << '\n';
    return 0;
}
