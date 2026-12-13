// #87 Sort a linked list (Merge Sort)
// Approach: top-down merge sort. Split at the middle with slow/fast pointers, sort each half
//           recursively, merge the two sorted halves. Linked lists need no extra array to merge.
// Time: O(n log n)   Space: O(log n) recursion stack
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

ListNode* merge(ListNode* a, ListNode* b) {
    ListNode dummy(0);
    ListNode* t = &dummy;
    while (a && b) {
        if (a->val <= b->val) { t->next = a; a = a->next; }
        else                  { t->next = b; b = b->next; }
        t = t->next;
    }
    t->next = a ? a : b;
    return dummy.next;
}

ListNode* sortList(ListNode* head) {
    if (!head || !head->next) return head;          // 0 or 1 node is sorted
    // slow ends at the FIRST middle so a 2-node list splits into 1 + 1 (no infinite recursion)
    ListNode* slow = head;
    ListNode* fast = head->next;
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    ListNode* right = slow->next;
    slow->next = nullptr;                            // cut into two halves
    return merge(sortList(head), sortList(right));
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
    ListNode* a = sortList(build({4, 2, 1, 3}));
    cout << "expected 1 -> 2 -> 3 -> 4 vs got " << toStr(a) << "\n";
    ListNode* b = sortList(build({-1, 5, 3, 4, 0}));
    cout << "expected -1 -> 0 -> 3 -> 4 -> 5 vs got " << toStr(b) << "\n";
    freeList(a); freeList(b);
    return 0;
}
