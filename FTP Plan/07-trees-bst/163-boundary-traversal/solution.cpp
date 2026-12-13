// #163 Boundary traversal
// Approach: root + left wall (top-down, no leaves) + all leaves (DFS, left->right)
//           + right wall (bottom-up, no leaves). Excluding leaves from the walls
//           guarantees no node is printed twice.
// Time: O(n)   Space: O(h)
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

bool isLeaf(TreeNode* n) { return !n->left && !n->right; }

void addLeaves(TreeNode* n, vector<int>& out) {
    if (!n) return;
    if (isLeaf(n)) { out.push_back(n->val); return; }
    addLeaves(n->left, out);     // left before right -> leaves come out left to right
    addLeaves(n->right, out);
}

vector<int> boundary(TreeNode* root) {
    vector<int> res;
    if (!root) return res;
    if (!isLeaf(root)) res.push_back(root->val);   // a lone root is added by addLeaves

    // left wall, top-down, skipping leaves
    for (TreeNode* cur = root->left; cur; cur = cur->left ? cur->left : cur->right)
        if (!isLeaf(cur)) res.push_back(cur->val);

    addLeaves(root, res);

    // right wall, collected top-down then appended bottom-up
    vector<int> wall;
    for (TreeNode* cur = root->right; cur; cur = cur->right ? cur->right : cur->left)
        if (!isLeaf(cur)) wall.push_back(cur->val);
    res.insert(res.end(), wall.rbegin(), wall.rend());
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
        / \   / \
       4   5 6   7
          / \
         8   9
    */
    TreeNode* root = build({1, 2, 3, 4, 5, 6, 7, N, N, 8, 9});
    cout << "expected [1,2,4,8,9,6,7,3] vs got " << show(boundary(root)) << "\n";
    cout << "expected [1] vs got " << show(boundary(build({1}))) << " (single node)\n";
    /*
        1
         \
          2
         / \
        3   4
    */
    cout << "expected [1,3,4,2] vs got " << show(boundary(build({1, N, 2, 3, 4}))) << " (no left subtree)\n";
    return 0;
}
