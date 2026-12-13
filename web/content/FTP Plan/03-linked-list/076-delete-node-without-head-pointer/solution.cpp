// #76 Delete node without head pointer
// Approach: we cannot reach the previous node, so instead of deleting THIS node we
//           copy the next node's value into it and delete the next node.
//           Precondition: the given node is not the tail.
// Time: O(1)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

void deleteNode(ListNode* node) {
    ListNode* victim = node->next;   // the node we will physically remove
    node->val = victim->val;         // take over its value...
    node->next = victim->next;       // ...and its link
    delete victim;
}

ListNode* build(const vector<int>& v) {
    ListNode dummy(0);
    ListNode* tail = &dummy;
    for (int x : v) { tail->next = new ListNode(x); tail = tail->next; }
    return dummy.next;
}
string toStr(ListNode* h) {
    if (!h) return "(empty)";
    string s;
    for (; h; h = h->next) s += to_string(h->val) + (h->next ? " -> " : "");
    return s;
}
void freeList(ListNode* h) {
    while (h) { ListNode* n = h->next; delete h; h = n; }
}

int main() {
    ListNode* a = build({4, 5, 1, 9});
    deleteNode(a->next);                          // we are handed only the node with value 5
    cout << "expected 4 -> 1 -> 9 vs got " << toStr(a) << "\n";

    ListNode* b = build({4, 5, 1, 9});
    deleteNode(b->next->next);                    // node with value 1
    cout << "expected 4 -> 5 -> 9 vs got " << toStr(b) << "\n";
    freeList(a); freeList(b);
    return 0;
}
