// #195 Snake and ladder problem
// Approach: BFS over board cells; from cell c the next nodes are c+1..c+6 after applying any snake
//           or ladder. Each BFS level is one throw.
// Time: O(cells * 6)   Space: O(cells)
#include <bits/stdc++.h>
using namespace std;

int minThrow(int N, const vector<int>& arr, int cells = 30) {
    vector<int> jump(cells + 1);
    iota(jump.begin(), jump.end(), 0);            // default: no jump
    for (int i = 0; i < N; i++) jump[arr[2 * i]] = arr[2 * i + 1];
    vector<int> dist(cells + 1, -1);
    queue<int> q;
    dist[1] = 0;
    q.push(1);
    while (!q.empty()) {
        int c = q.front(); q.pop();
        if (c == cells) return dist[c];
        for (int d = 1; d <= 6 && c + d <= cells; d++) {
            int nxt = jump[c + d];                // follow snake/ladder before marking visited
            if (dist[nxt] == -1) {
                dist[nxt] = dist[c] + 1;
                q.push(nxt);
            }
        }
    }
    return -1;
}

int main() {
    vector<int> arr = {3, 22, 5, 8, 11, 26, 20, 29, 17, 4, 19, 7, 27, 1, 21, 9};
    cout << "expected 3 vs got " << minThrow(8, arr) << "\n";
    cout << "expected 5 vs got " << minThrow(0, {}) << "\n";   // plain board: 29 steps / 6 -> 5 throws
    return 0;
}
