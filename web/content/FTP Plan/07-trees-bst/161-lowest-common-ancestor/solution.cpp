// #161 Lowest common ancestor (LCA)
// Approach: postorder search. Return the node if it is p or q; if p and q are
//           found in different subtrees, the current node is the LCA.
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

TreeNode* find(TreeNode* root, int v) {
    if (!root || root->val == v) return root;
    TreeNode* l = find(root->left, v);
    return l ? l : find(root->right, v);
}

TreeNode* lca(TreeNode* root, TreeNode* p, TreeNode* q) {
    if (!root || root == p || root == q) return root;   // found a target (or dead end)
    TreeNode* L = lca(root->left, p, q);
    TreeNode* R = lca(root->right, p, q);
    if (L && R) return root;                             // p and q split here
    return L ? L : R;                                    // bubble up the side that found something
}

int main() {
    /*
                3
             /     \
            5       1
           / \     / \
          6   2   0   8
             / \
            7   4
    */
    TreeNode* root = build({3, 5, 1, 6, 2, 0, 8, N, N, 7, 4});
    auto run = [&](int a, int b, int expected) {
        TreeNode* r = lca(root, find(root, a), find(root, b));
        cout << "lca(" << a << "," << b << "): expected " << expected << " vs got " << r->val << "\n";
    };
    run(5, 1, 3);
    run(5, 4, 5);
    run(7, 8, 3);
    run(6, 4, 5);
    return 0;
}
