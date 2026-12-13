// #159 Diameter of binary tree
// Approach: postorder height(); at each node the longest path bending there has
//           lh + rh edges -> keep a global max, return 1 + max(lh, rh) upward.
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

class Solution {
    int best = 0;
    int height(TreeNode* n) {
        if (!n) return 0;
        int lh = height(n->left);
        int rh = height(n->right);
        best = max(best, lh + rh);   // path that bends at n: lh + rh edges
        return 1 + max(lh, rh);      // parent can extend only one arm
    }
public:
    int diameterOfBinaryTree(TreeNode* root) {
        best = 0;
        height(root);
        return best;
    }
};

int main() {
    Solution s;
    /*
            1
           / \
          2   3
         / \
        4   5
    */
    cout << "expected 3 vs got " << s.diameterOfBinaryTree(build({1, 2, 3, 4, 5})) << "\n";
    /*
        longest path avoids the root: 5-3-2-4-6 (4 edges)
            1
           /
          2
         / \
        3   4
       /     \
      5       6
    */
    cout << "expected 4 vs got " << s.diameterOfBinaryTree(build({1, 2, N, 3, 4, 5, N, N, 6})) << "\n";
    return 0;
}
