// #152 Inorder traversal
// Approach: Left -> Node -> Right. Recursive version plus an iterative version
//           that pushes the left spine onto a stack, pops, visits, then goes right.
// Time: O(n)   Space: O(h) (h = height; O(n) for a skewed tree)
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

void inorderRec(TreeNode* n, vector<int>& out) {
    if (!n) return;
    inorderRec(n->left, out);
    out.push_back(n->val);   // visit between the two subtrees
    inorderRec(n->right, out);
}

vector<int> inorderIter(TreeNode* root) {
    vector<int> res;
    stack<TreeNode*> st;
    TreeNode* cur = root;
    while (cur || !st.empty()) {   // stack may be empty while cur walks a right subtree
        while (cur) {              // slide down the left spine
            st.push(cur);
            cur = cur->left;
        }
        cur = st.top(); st.pop();  // leftmost unvisited node
        res.push_back(cur->val);
        cur = cur->right;          // then its right subtree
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
    inorderRec(root, rec);
    cout << "expected [4,2,5,1,3,6] vs got " << show(rec) << " (recursive)\n";
    cout << "expected [4,2,5,1,3,6] vs got " << show(inorderIter(root)) << " (iterative)\n";
    return 0;
}
