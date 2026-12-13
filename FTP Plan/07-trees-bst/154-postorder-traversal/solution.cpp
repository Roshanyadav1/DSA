// #154 Postorder traversal
// Approach: Left -> Right -> Node. Recursive version plus the iterative
//           "Node-Right-Left preorder, then reverse" trick.
// Time: O(n)   Space: O(h) stack (+ O(n) output)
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

void postorderRec(TreeNode* n, vector<int>& out) {
    if (!n) return;
    postorderRec(n->left, out);
    postorderRec(n->right, out);
    out.push_back(n->val);   // visit after both subtrees
}

vector<int> postorderIter(TreeNode* root) {
    vector<int> res;
    if (!root) return res;
    stack<TreeNode*> st;
    st.push(root);
    while (!st.empty()) {
        TreeNode* n = st.top(); st.pop();
        res.push_back(n->val);            // builds Node-Right-Left order
        if (n->left) st.push(n->left);    // left pushed first -> popped after right
        if (n->right) st.push(n->right);
    }
    reverse(res.begin(), res.end());      // Node-Right-Left reversed = Left-Right-Node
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
    postorderRec(root, rec);
    cout << "expected [4,5,2,6,3,1] vs got " << show(rec) << " (recursive)\n";
    cout << "expected [4,5,2,6,3,1] vs got " << show(postorderIter(root)) << " (iterative)\n";
    return 0;
}
