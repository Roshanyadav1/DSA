// #241 Implement Disjoint Set Union (DSU)
// Approach: Forest of parent pointers. find() uses path compression (iterative, no deep
//           recursion); unite() uses union by size. A component counter is kept in O(1).
// Time    : O(alpha(n)) amortised per operation (practically constant)
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

class DSU {
    vector<int> parent, sz;
    int count;

public:
    explicit DSU(int n) : parent(n), sz(n, 1), count(n) { iota(parent.begin(), parent.end(), 0); }

    int find(int x) {
        int root = x;
        while (parent[root] != root) root = parent[root];   // 1) locate the root
        while (parent[x] != root) {                         // 2) path compression
            int next = parent[x];
            parent[x] = root;
            x = next;
        }
        return root;
    }

    bool unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return false;              // already in the same set (cycle edge)
        if (sz[ra] < sz[rb]) swap(ra, rb);       // union by size: small tree under big
        parent[rb] = ra;
        sz[ra] += sz[rb];
        count--;
        return true;
    }

    bool connected(int a, int b) { return find(a) == find(b); }
    int components() const { return count; }
};

int main() {
    auto b = [](bool v) { return v ? "true" : "false"; };
    DSU d(5);
    cout << "unite(0,1):     expected true  vs got " << b(d.unite(0, 1)) << "\n";
    cout << "unite(2,3):     expected true  vs got " << b(d.unite(2, 3)) << "\n";
    cout << "connected(0,1): expected true  vs got " << b(d.connected(0, 1)) << "\n";
    cout << "connected(1,2): expected false vs got " << b(d.connected(1, 2)) << "\n";
    cout << "unite(1,3):     expected true  vs got " << b(d.unite(1, 3)) << "\n";
    cout << "connected(0,2): expected true  vs got " << b(d.connected(0, 2)) << "\n";
    cout << "unite(0,3):     expected false vs got " << b(d.unite(0, 3)) << "\n";
    cout << "components():   expected 2     vs got " << d.components() << "\n";
    return 0;
}
