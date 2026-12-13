// #168 Maximum path sum in binary tree
// Approach: postorder gain(); drop negative child gains (max(0, ...)), record the
//           path bending at each node (val + L + R) in a global max, and return the
//           best single arm (val + max(L, R)) to the parent.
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
    int best = INT_MIN;          // INT_MIN, not 0: all-negative trees must work
    int gain(TreeNode* n) {
        if (!n) return 0;
        int L = max(0, gain(n->left));    // a negative branch is better skipped
        int R = max(0, gain(n->right));
        best = max(best, n->val + L + R); // path that bends at n
        return n->val + max(L, R);        // parent may extend only one arm
    }
public:
    int maxPathSum(TreeNode* root) {
        best = INT_MIN;
        gain(root);
        return best;
    }
};

int main() {
    Solution s;
    /*
           -10
           /  \
          9    20
              /  \
             15   7
    */
    cout << "expected 42 vs got " << s.maxPathSum(build({-10, 9, 20, N, N, 15, 7})) << "\n";
    cout << "expected 6 vs got " << s.maxPathSum(build({1, 2, 3})) << "\n";
    cout << "expected -1 vs got " << s.maxPathSum(build({-2, -1})) << " (all negative)\n";
    return 0;
}
