// #162 Check if tree is balanced
// Approach: bottom-up height with -1 as an "unbalanced" sentinel that short-circuits
//           all the way to the root.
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

// Returns the height of the subtree, or -1 if it is not balanced.
int check(TreeNode* n) {
    if (!n) return 0;
    int lh = check(n->left);
    if (lh == -1) return -1;              // left already unbalanced: stop early
    int rh = check(n->right);
    if (rh == -1) return -1;
    if (abs(lh - rh) > 1) return -1;      // imbalance at this node
    return 1 + max(lh, rh);
}

bool isBalanced(TreeNode* root) { return check(root) != -1; }

int main() {
    cout << boolalpha;
    cout << "expected true vs got " << isBalanced(build({3, 9, 20, N, N, 15, 7})) << "\n";
    cout << "expected false vs got " << isBalanced(build({1, 2, 2, 3, 3, N, N, 4, 4})) << "\n";
    cout << "expected true vs got " << isBalanced(nullptr) << " (empty)\n";
    cout << "expected false vs got " << isBalanced(build({1, N, 2, N, 3})) << " (3-node chain)\n";
    return 0;
}
