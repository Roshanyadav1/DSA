// #80 Flatten a linked list
// Approach: every "next" node heads a sorted vertical "bottom" list. Flatten recursively from
//           the right: flatten(head->next) is one sorted bottom-list, then merge head's
//           bottom-list into it (same as merging two sorted lists).
// Time: O(N * k) where N = total nodes, k = number of vertical lists
// Space: O(k) recursion stack
#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node* next;     // to the head of the next vertical list
    Node* bottom;   // down the current vertical list
    Node(int x) : data(x), next(nullptr), bottom(nullptr) {}
};

// Merge two sorted lists linked through 'bottom'.
Node* mergeBottom(Node* a, Node* b) {
    Node dummy(0);
    Node* tail = &dummy;
    while (a && b) {
        if (a->data <= b->data) { tail->bottom = a; a = a->bottom; }
        else                    { tail->bottom = b; b = b->bottom; }
        tail = tail->bottom;
        tail->next = nullptr;              // result uses only bottom pointers
    }
    tail->bottom = a ? a : b;
    for (Node* p = tail->bottom; p; p = p->bottom) p->next = nullptr;   // clear leftover next links
    return dummy.bottom;
}

Node* flatten(Node* root) {
    if (!root || !root->next) return root;   // zero or one vertical list: already flat
    Node* rest = flatten(root->next);        // right side becomes one sorted list
    return mergeBottom(root, rest);
}

// Build one vertical list from values, linked via bottom.
Node* column(const vector<int>& v) {
    Node dummy(0);
    Node* t = &dummy;
    for (int x : v) { t->bottom = new Node(x); t = t->bottom; }
    return dummy.bottom;
}
string toStr(Node* h) {
    string s;
    for (; h; h = h->bottom) s += to_string(h->data) + (h->bottom ? " -> " : "");
    return s;
}
void freeBottom(Node* h) {
    while (h) { Node* n = h->bottom; delete h; h = n; }
}

int main() {
    // 5 -> 10 -> 19 -> 28
    // |    |     |     |
    // 7    20    22    35
    // |          |     |
    // 8          50    40
    // |                |
    // 30               45
    Node* c1 = column({5, 7, 8, 30});
    Node* c2 = column({10, 20});
    Node* c3 = column({19, 22, 50});
    Node* c4 = column({28, 35, 40, 45});
    c1->next = c2; c2->next = c3; c3->next = c4;

    Node* flat = flatten(c1);
    cout << "expected 5 -> 7 -> 8 -> 10 -> 19 -> 20 -> 22 -> 28 -> 30 -> 35 -> 40 -> 45 -> 50\n"
         << "     got " << toStr(flat) << "\n";
    freeBottom(flat);   // every node is now on the single bottom chain
    return 0;
}
