// #160 Maximum depth of binary tree
// Approach: BFS level counting (stack-safe) + the one-line recursive DFS for comparison.
// Time: O(n)   Space: O(w) for BFS, O(h) for DFS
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

int maxDepthBFS(TreeNode* root) {
    if (!root) return 0;
    queue<TreeNode*> q;
    q.push(root);
    int depth = 0;
    while (!q.empty()) {
        depth++;                              // one round = one level
        int sz = q.size();
        while (sz--) {
            TreeNode* cur = q.front(); q.pop();
            if (cur->left) q.push(cur->left);
            if (cur->right) q.push(cur->right);
        }
    }
    return depth;
}

int maxDepthDFS(TreeNode* root) {
    return root ? 1 + max(maxDepthDFS(root->left), maxDepthDFS(root->right)) : 0;
}

int main() {
    /*
            3
           / \
          9   20
             /  \
            15   7
    */
    TreeNode* root = build({3, 9, 20, N, N, 15, 7});
    cout << "expected 3 vs got " << maxDepthBFS(root) << " (BFS)\n";
    cout << "expected 3 vs got " << maxDepthDFS(root) << " (DFS)\n";

    // Deep chain of 100000 nodes: BFS handles it without recursion.
    TreeNode* chain = new TreeNode(0);
    TreeNode* p = chain;
    for (int i = 1; i < 100000; i++) { p->right = new TreeNode(i); p = p->right; }
    cout << "expected 100000 vs got " << maxDepthBFS(chain) << " (skewed, BFS)\n";
    return 0;
}
