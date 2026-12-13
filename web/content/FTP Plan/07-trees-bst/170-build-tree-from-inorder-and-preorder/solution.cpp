// #170 Build tree from inorder & preorder
// Approach: preorder gives the next root; its index in inorder (hash map) splits
//           the range into left/right subtrees. Build left first so a shared
//           preorder pointer stays in sync.
// Time: O(n)   Space: O(n)
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution {
    unordered_map<int, int> pos;   // value -> index in inorder
    int preIdx = 0;
    TreeNode* build(const vector<int>& pre, int lo, int hi) {
        if (lo > hi) return nullptr;              // empty inorder range
        int rootVal = pre[preIdx++];              // preorder picks the root
        TreeNode* root = new TreeNode(rootVal);
        int m = pos[rootVal];                     // inorder splits around it
        root->left = build(pre, lo, m - 1);       // left first: preorder lists it first
        root->right = build(pre, m + 1, hi);
        return root;
    }
public:
    TreeNode* buildTree(const vector<int>& preorder, const vector<int>& inorder) {
        pos.clear();
        preIdx = 0;
        for (int i = 0; i < (int)inorder.size(); i++) pos[inorder[i]] = i;
        return build(preorder, 0, (int)inorder.size() - 1);
    }
};

// Level order with "null" markers, trailing nulls trimmed (LeetCode format).
string levelString(TreeNode* root) {
    vector<string> out;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* cur = q.front(); q.pop();
        if (!cur) { out.push_back("null"); continue; }
        out.push_back(to_string(cur->val));
        q.push(cur->left);
        q.push(cur->right);
    }
    while (!out.empty() && out.back() == "null") out.pop_back();
    string s = "[";
    for (size_t i = 0; i < out.size(); i++) s += (i ? "," : "") + out[i];
    return s + "]";
}

int main() {
    Solution s;
    /*
            3
           / \
          9   20
             /  \
            15   7
    */
    TreeNode* root = s.buildTree({3, 9, 20, 15, 7}, {9, 3, 15, 20, 7});
    cout << "expected [3,9,20,null,null,15,7] vs got " << levelString(root) << "\n";
    cout << "expected [-1] vs got " << levelString(s.buildTree({-1}, {-1})) << "\n";
    cout << "expected [] vs got " << levelString(s.buildTree({}, {})) << "\n";
    return 0;
}
