// Problem : Network Delay Time (LeetCode 743)
// Approach: Dijkstra from k with a min-heap (lazy deletion of stale entries).
//           Answer = the largest shortest-path distance, or -1 if a node is unreachable.
// Time    : O((V + E) log V)
// Space   : O(V + E)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int networkDelayTime(const vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int, int>>> adj(n + 1);          // 1-indexed: adj[u] = {(v, w)}
        for (auto& t : times) adj[t[0]].push_back({t[1], t[2]});

        const int INF = INT_MAX;
        vector<int> dist(n + 1, INF);
        // min-heap of (distance so far, node)
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        dist[k] = 0;
        pq.push({0, k});
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d > dist[u]) continue;                      // stale: a shorter path was found already
            for (auto [v, w] : adj[u]) {
                if (d + w < dist[v]) {                      // relax edge u -> v
                    dist[v] = d + w;
                    pq.push({dist[v], v});
                }
            }
        }
        int ans = 0;
        for (int v = 1; v <= n; v++) {
            if (dist[v] == INF) return -1;                  // someone never gets the signal
            ans = max(ans, dist[v]);                        // slowest arrival
        }
        return ans;
    }
};

int main() {
    Solution sol;
    cout << "Example 1: " << sol.networkDelayTime({{2, 1, 1}, {2, 3, 1}, {3, 4, 1}}, 4, 2) << "\n";  // 2
    cout << "Example 2: " << sol.networkDelayTime({{1, 2, 1}}, 2, 1) << "\n";                        // 1
    cout << "Example 3: " << sol.networkDelayTime({{1, 2, 1}}, 2, 2) << "\n";                        // -1
    // Extra: direct edge 1->3 (w=4) is beaten by 1->2->3 (1+2 = 3)
    cout << "Extra    : " << sol.networkDelayTime({{1, 2, 1}, {1, 3, 4}, {2, 3, 2}}, 3, 1) << "\n";  // 3
    return 0;
}
