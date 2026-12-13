// #175 Recover BST with swapped nodes
// Approach: iterative inorder tracking prev. At each "drop" (prev->val > cur->val):
//           first drop -> first = prev; every drop -> second = cur. Swap their values.
//           Handles both adjacent (one drop) and non-adjacent (two drops) swaps.
// Time: O(n)   Space: O(h)  (O(1) possible with Morris traversal)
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

void recoverTree(TreeNode* root) {
    TreeNode *first = nullptr, *second = nullptr, *prev = nullptr;
    stack<TreeNode*> st;
    TreeNode* cur = root;
    while (cur || !st.empty()) {
        while (cur) { st.push(cur); cur = cur->left; }
        cur = st.top(); st.pop();
        if (prev && prev->val > cur->val) {   // a drop in the sorted order
            if (!first) first = prev;         // left side of the FIRST drop
            second = cur;                     // right side of the LAST drop
        }
        prev = cur;
        cur = cur->right;
    }
    if (first && second) swap(first->val, second->val);
}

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
    /*
            3                2
           / \              / \
          1   4    ==>     1   4
             /                /
            2                3
    */
    TreeNode* a = build({3, 1, 4, N, N, 2});      // inorder 1 3 2 4: adjacent swap, one drop
    recoverTree(a);
    cout << "expected [2,1,4,null,null,3] vs got " << levelString(a) << "\n";

    TreeNode* b = build({1, 3, N, N, 2});         // inorder 3 2 1: non-adjacent swap, two drops
    recoverTree(b);
    cout << "expected [3,1,null,null,2] vs got " << levelString(b) << "\n";
    return 0;
}
