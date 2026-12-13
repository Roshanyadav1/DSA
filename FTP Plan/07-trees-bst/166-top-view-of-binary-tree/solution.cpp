// #166 Top view of binary tree
// Approach: BFS with horizontal distance (hd); the FIRST node seen for each hd
//           is the topmost, i.e. visible from above. std::map keeps hd sorted.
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

vector<int> topView(TreeNode* root) {
    vector<int> res;
    if (!root) return res;
    map<int, int> top;                       // hd -> first (topmost) value
    queue<pair<TreeNode*, int>> q;
    q.push({root, 0});
    while (!q.empty()) {
        auto [node, hd] = q.front(); q.pop();
        if (!top.count(hd)) top[hd] = node->val;   // first visit wins
        if (node->left) q.push({node->left, hd - 1});
        if (node->right) q.push({node->right, hd + 1});
    }
    for (auto& [hd, v] : top) res.push_back(v);
    return res;
}

string show(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    /*
             1
           /   \
          2     3
           \
            4
             \
              5
               \
                6
    */
    TreeNode* root = build({1, 2, 3, N, 4, N, N, N, 5, N, 6});
    cout << "expected [2,1,3,6] vs got " << show(topView(root)) << "\n";
    cout << "expected [4,2,1,3,7] vs got " << show(topView(build({1, 2, 3, 4, 5, 6, 7}))) << "\n";
    return 0;
}
