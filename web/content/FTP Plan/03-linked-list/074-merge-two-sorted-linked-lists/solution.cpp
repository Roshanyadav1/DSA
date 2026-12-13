// #74 Merge two sorted linked lists
// Approach: dummy head + tail pointer. Repeatedly splice the smaller front node,
//           then attach whatever remains of the non-empty list.
// Time: O(n + m)   Space: O(1) (nodes are re-linked, not copied)
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

ListNode* mergeTwoLists(ListNode* a, ListNode* b) {
    ListNode dummy(0);                 // dummy avoids a special case for the first node
    ListNode* tail = &dummy;
    while (a && b) {
        if (a->val <= b->val) { tail->next = a; a = a->next; }   // <= keeps it stable
        else                  { tail->next = b; b = b->next; }
        tail = tail->next;
    }
    tail->next = a ? a : b;            // one list is exhausted; append the other in one go
    return dummy.next;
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
    ListNode* m1 = mergeTwoLists(build({1, 2, 4}), build({1, 3, 4}));
    cout << "expected 1 -> 1 -> 2 -> 3 -> 4 -> 4 vs got " << toStr(m1) << "\n";
    ListNode* m2 = mergeTwoLists(build({}), build({0}));
    cout << "expected 0 vs got " << toStr(m2) << "\n";
    freeList(m1); freeList(m2);
    return 0;
}
