// #167 Bottom view of binary tree
// Approach: BFS with horizontal distance (hd); overwrite map[hd] on every visit so
//           the LAST (bottommost, later-in-level-order) node per column remains.
// Time: O(n log n)   Space: O(n)
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

const int N = INT_MIN;  // marks a missing child in level-order input

TreeNode* build(const vector<int>& a) {
    if (a.empty() || a[0] == N) return nullptr;
    TreeNode* root = new TreeNode(a[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* cur = q.front(); q.pop();
        if (i < a.size() && a[i] != N) { cur->left = new TreeNode(a[i]); q.push(cur->left); }
        i++;
        if (i < a.size() && a[i] != N) { cur->right = new TreeNode(a[i]); q.push(cur->right); }
        i++;
    }
    return root;
}

vector<int> bottomView(TreeNode* root) {
    vector<int> res;
    if (!root) return res;
    map<int, int> bottom;                    // hd -> last seen value
    queue<pair<TreeNode*, int>> q;
    q.push({root, 0});
    while (!q.empty()) {
        auto [node, hd] = q.front(); q.pop();
        bottom[hd] = node->val;              // later (deeper) nodes overwrite earlier ones
        if (node->left) q.push({node->left, hd - 1});
        if (node->right) q.push({node->right, hd + 1});
    }
    for (auto& [hd, v] : bottom) res.push_back(v);
    return res;
}

string show(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    /*
                  20
                /    \
               8      22
              / \       \
             5   3       25
                / \
              10   14
    */
    TreeNode* root = build({20, 8, 22, 5, 3, N, 25, N, N, 10, 14});
    cout << "expected [5,10,3,14,25] vs got " << show(bottomView(root)) << "\n";
    // 5 and 6 tie at hd 0, depth 2 -> later one (6) wins
    cout << "expected [4,2,6,3,7] vs got " << show(bottomView(build({1, 2, 3, 4, 5, 6, 7}))) << "\n";
    return 0;
}
