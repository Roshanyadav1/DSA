// #156 Count nodes of tree
// Approach: (1) any tree: 1 + count(left) + count(right)  -> O(n)
//           (2) complete tree: if leftmost depth == rightmost depth the subtree is
//               perfect and has 2^h - 1 nodes, else recurse  -> O(log^2 n)
// Time: O(n) / O(log^2 n)   Space: O(h)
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

int countSimple(TreeNode* root) {
    if (!root) return 0;
    return 1 + countSimple(root->left) + countSimple(root->right);
}

int countComplete(TreeNode* root) {
    if (!root) return 0;
    int lh = 0, rh = 0;
    for (TreeNode* p = root; p; p = p->left) lh++;   // depth along the left spine
    for (TreeNode* p = root; p; p = p->right) rh++;  // depth along the right spine
    if (lh == rh) return (1 << lh) - 1;              // perfect subtree: closed formula
    return 1 + countComplete(root->left) + countComplete(root->right);
}

int main() {
    /*
            1
          /   \
         2     3
        / \   /
       4   5 6
    */
    TreeNode* root = build({1, 2, 3, 4, 5, 6});
    cout << "expected 6 vs got " << countSimple(root) << " (simple DFS)\n";
    cout << "expected 6 vs got " << countComplete(root) << " (complete-tree trick)\n";
    TreeNode* perfect = build({1, 2, 3, 4, 5, 6, 7});
    cout << "expected 7 vs got " << countComplete(perfect) << " (perfect tree)\n";
    cout << "expected 0 vs got " << countComplete(nullptr) << " (empty)\n";
    return 0;
}
