// #37 Sparse table for RMQ
// Approach: st[j][i] = min of arr[i .. i + 2^j - 1], built from two halves of length 2^(j-1).
//           Query [l, r] = min of two overlapping power-of-two blocks (min is idempotent).
// Time: O(n log n) build, O(1) per query   Space: O(n log n)
#include <bits/stdc++.h>
using namespace std;

class SparseTable {
    vector<vector<int>> st;
    vector<int> lg;  // lg[x] = floor(log2(x))
public:
    explicit SparseTable(const vector<int>& arr) {
        int n = arr.size();
        lg.assign(n + 1, 0);
        for (int x = 2; x <= n; x++) lg[x] = lg[x / 2] + 1;
        int LOG = lg[n] + 1;
        st.assign(LOG, vector<int>(n));
        st[0] = arr;                                              // blocks of length 1
        for (int j = 1; j < LOG; j++)
            for (int i = 0; i + (1 << j) <= n; i++)
                st[j][i] = min(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]); // left half, right half
    }
    int query(int l, int r) const {
        int k = lg[r - l + 1];                                    // largest power of two <= length
        return min(st[k][l], st[k][r - (1 << k) + 1]);            // block from l, block ending at r
    }
};

int main() {
    SparseTable table({7, 2, 3, 0, 5, 10, 3, 12, 18});
    vector<tuple<int, int, int>> queries = {{0, 4, 0}, {4, 7, 3}, {7, 8, 12}, {5, 5, 10}, {0, 8, 0}};
    for (auto& [l, r, expected] : queries)
        cout << "min(" << l << ", " << r << "): expected " << expected << " vs got " << table.query(l, r) << '\n';
    return 0;
}
