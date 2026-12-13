// #78 Intersection point of two linked lists
// Approach: two pointers pA, pB. When one reaches the end, redirect it to the OTHER list's head.
//           Both then walk lenA + lenB nodes, so they arrive at the intersection together
//           (or both reach nullptr together if there is none).
// Time: O(m + n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

ListNode* getIntersectionNode(ListNode* headA, ListNode* headB) {
    ListNode* pA = headA;
    ListNode* pB = headB;
    while (pA != pB) {                       // compare node ADDRESSES, not values
        pA = pA ? pA->next : headB;          // end of A -> jump to B
        pB = pB ? pB->next : headA;          // end of B -> jump to A
    }
    return pA;                               // intersection node or nullptr
}

ListNode* build(const vector<int>& v) {
    ListNode dummy(0);
    ListNode* tail = &dummy;
    for (int x : v) { tail->next = new ListNode(x); tail = tail->next; }
    return dummy.next;
}
ListNode* lastNode(ListNode* h) { while (h->next) h = h->next; return h; }
void freeList(ListNode* h) {
    while (h) { ListNode* n = h->next; delete h; h = n; }
}

int main() {
    // A:      4 -> 1 --+
    //                  +--> 8 -> 4 -> 5   (shared tail)
    // B: 5 -> 6 -> 1 --+
    ListNode* common = build({8, 4, 5});
    ListNode* a = build({4, 1});
    ListNode* b = build({5, 6, 1});
    lastNode(a)->next = common;
    lastNode(b)->next = common;
    ListNode* x = getIntersectionNode(a, b);
    cout << "expected 8 vs got " << (x ? to_string(x->val) : "null") << "\n";

    // Free safely: cut the private parts off the shared tail, then free each part once.
    for (ListNode* p = a; p; p = p->next) if (p->next == common) { p->next = nullptr; break; }
    for (ListNode* p = b; p; p = p->next) if (p->next == common) { p->next = nullptr; break; }
    freeList(a); freeList(b); freeList(common);

    // No intersection: 2 -> 6 -> 4 and 1 -> 5
    ListNode* c = build({2, 6, 4});
    ListNode* d = build({1, 5});
    ListNode* y = getIntersectionNode(c, d);
    cout << "expected null vs got " << (y ? to_string(y->val) : "null") << "\n";
    freeList(c); freeList(d);
    return 0;
}
