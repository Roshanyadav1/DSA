// #157 Check if two trees are identical
// Approach: walk both trees in lockstep; roots equal && left subtrees identical
//           && right subtrees identical. Null checks decide the shape.
// Time: O(min(n, m))   Space: O(h)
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

bool isSameTree(TreeNode* p, TreeNode* q) {
    if (!p && !q) return true;                 // both ended at the same spot
    if (!p || !q) return false;                // shape differs
    if (p->val != q->val) return false;        // value differs
    return isSameTree(p->left, q->left) && isSameTree(p->right, q->right);
}

int main() {
    cout << boolalpha;
    TreeNode* a = build({1, 2, 3});
    TreeNode* b = build({1, 2, 3});
    cout << "expected true vs got " << isSameTree(a, b) << "\n";

    TreeNode* c = build({1, 2});        // 2 is the left child
    TreeNode* d = build({1, N, 2});     // 2 is the right child
    cout << "expected false vs got " << isSameTree(c, d) << "\n";

    cout << "expected true vs got " << isSameTree(nullptr, nullptr) << " (both empty)\n";
    return 0;
}
