// #71 Reverse a linked list
// Approach: iterative three-pointer reversal (prev, cur, nxt): flip one link per step.
//           A recursive version is included for comparison.
// Time: O(n)   Space: O(1) iterative, O(n) recursive (call stack)
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

ListNode* reverseList(ListNode* head) {
    ListNode* prev = nullptr;
    ListNode* cur = head;
    while (cur) {
        ListNode* nxt = cur->next;   // save the rest before we break the link
        cur->next = prev;            // flip this link
        prev = cur;
        cur = nxt;
    }
    return prev;                     // old tail is the new head
}

ListNode* reverseRecursive(ListNode* head) {
    if (!head || !head->next) return head;
    ListNode* newHead = reverseRecursive(head->next);
    head->next->next = head;         // the node after head now points back to head
    head->next = nullptr;            // head becomes the tail of the reversed part
    return newHead;
}

// ---------- demo helpers ----------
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
    ListNode* a = reverseList(build({1, 2, 3, 4, 5}));
    cout << "expected 5 -> 4 -> 3 -> 2 -> 1 vs got " << toStr(a) << "\n";
    ListNode* b = reverseRecursive(build({1, 2}));
    cout << "expected 2 -> 1 vs got " << toStr(b) << "\n";
    ListNode* c = reverseList(build({}));
    cout << "expected (empty) vs got " << toStr(c) << "\n";
    freeList(a); freeList(b); freeList(c);
    return 0;
}
