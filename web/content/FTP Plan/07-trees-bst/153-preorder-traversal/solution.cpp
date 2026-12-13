// #153 Preorder traversal
// Approach: Node -> Left -> Right. Recursive version plus an iterative stack
//           version (push right before left so left is popped first).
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

void preorderRec(TreeNode* n, vector<int>& out) {
    if (!n) return;
    out.push_back(n->val);   // visit before the subtrees
    preorderRec(n->left, out);
    preorderRec(n->right, out);
}

vector<int> preorderIter(TreeNode* root) {
    vector<int> res;
    if (!root) return res;
    stack<TreeNode*> st;
    st.push(root);
    while (!st.empty()) {
        TreeNode* n = st.top(); st.pop();
        res.push_back(n->val);
        if (n->right) st.push(n->right);  // pushed first -> popped later
        if (n->left) st.push(n->left);    // popped next (LIFO)
    }
    return res;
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
    vector<int> rec;
    preorderRec(root, rec);
    cout << "expected [1,2,4,5,3,6] vs got " << show(rec) << " (recursive)\n";
    cout << "expected [1,2,4,5,3,6] vs got " << show(preorderIter(root)) << " (iterative)\n";
    return 0;
}
