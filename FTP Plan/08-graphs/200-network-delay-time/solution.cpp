// #200 Network delay time (Dijkstra variant)
// Approach: Dijkstra from k gives the time each node first receives the signal; the answer is the
//           maximum of those times, or -1 if some node is unreachable.
// Time: O(E log V)   Space: O(V + E)
#include <bits/stdc++.h>
using namespace std;

int networkDelayTime(const vector<vector<int>>& times, int n, int k) {
    vector<vector<pair<int, int>>> adj(n + 1);           // nodes are 1-indexed
    for (auto& t : times) adj[t[0]].push_back({t[1], t[2]});
    const int INF = INT_MAX;
    vector<int> dist(n + 1, INF);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    dist[k] = 0;
    pq.push({0, k});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;                       // stale entry
        for (auto [v, w] : adj[u]) {
            if (d + w < dist[v]) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        if (dist[i] == INF) return -1;                   // someone never gets the signal
        ans = max(ans, dist[i]);
    }
    return ans;
}

int main() {
    cout << "expected 2 vs got " << networkDelayTime({{2, 1, 1}, {2, 3, 1}, {3, 4, 1}}, 4, 2) << "\n";
    cout << "expected 1 vs got " << networkDelayTime({{1, 2, 1}}, 2, 1) << "\n";
    cout << "expected -1 vs got " << networkDelayTime({{1, 2, 1}}, 2, 2) << "\n";
    return 0;
}
