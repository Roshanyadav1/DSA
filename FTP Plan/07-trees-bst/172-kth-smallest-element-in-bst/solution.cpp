// #172 Kth smallest element in BST
// Approach: iterative inorder (sorted order for a BST); the k-th pop is the answer.
// Time: O(h + k)   Space: O(h)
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

int kthSmallest(TreeNode* root, int k) {
    stack<TreeNode*> st;
    TreeNode* cur = root;
    while (cur || !st.empty()) {
        while (cur) {                       // push the left spine
            st.push(cur);
            cur = cur->left;
        }
        TreeNode* node = st.top(); st.pop();  // next smallest value
        if (--k == 0) return node->val;       // k-th pop -> done, skip the rest
        cur = node->right;
    }
    return -1;                                // only if k > n
}

int main() {
    /*
            5
           / \
          3   6
         / \
        2   4
       /
      1
    */
    TreeNode* root = build({5, 3, 6, 2, 4, N, N, 1});
    cout << "expected 3 vs got " << kthSmallest(root, 3) << "\n";
    cout << "expected 1 vs got " << kthSmallest(root, 1) << " (minimum)\n";
    cout << "expected 6 vs got " << kthSmallest(root, 6) << " (maximum)\n";
    cout << "expected 1 vs got " << kthSmallest(build({3, 1, 4, N, 2}), 1) << "\n";
    return 0;
}
