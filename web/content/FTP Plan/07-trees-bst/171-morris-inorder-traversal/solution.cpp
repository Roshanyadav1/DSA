// #171 Morris inorder traversal
// Approach: thread the inorder predecessor's null right pointer back to the
//           current node (first visit), follow it back up, then remove it and
//           visit the node (second visit). No stack, no recursion.
// Time: O(n)   Space: O(1) extra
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

vector<int> morrisInorder(TreeNode* root) {
    vector<int> res;
    TreeNode* cur = root;
    while (cur) {
        if (!cur->left) {                    // nothing on the left: visit and go right
            res.push_back(cur->val);
            cur = cur->right;                // may follow a thread back up
        } else {
            TreeNode* pre = cur->left;       // inorder predecessor = rightmost of left subtree
            while (pre->right && pre->right != cur) pre = pre->right;
            if (!pre->right) {               // first arrival: build the thread
                pre->right = cur;
                cur = cur->left;
            } else {                         // second arrival: left side done
                pre->right = nullptr;        // remove the thread (restore the tree)
                res.push_back(cur->val);
                cur = cur->right;
            }
        }
    }
    return res;
}

void inorderRec(TreeNode* n, vector<int>& out) {
    if (!n) return;
    inorderRec(n->left, out);
    out.push_back(n->val);
    inorderRec(n->right, out);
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
         / \     \
        4   5     6
    */
    TreeNode* root = build({1, 2, 3, 4, 5, N, 6});
    cout << "expected [4,2,5,1,3,6] vs got " << show(morrisInorder(root)) << "\n";
    vector<int> check;
    inorderRec(root, check);                 // would loop / differ if threads were left behind
    cout << "tree restored: expected [4,2,5,1,3,6] vs got " << show(check) << "\n";
    cout << "expected [] vs got " << show(morrisInorder(nullptr)) << "\n";
    return 0;
}
