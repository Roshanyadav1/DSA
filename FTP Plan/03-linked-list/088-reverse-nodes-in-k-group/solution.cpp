// #88 Reverse nodes in k-group
// Approach: iterate group by group. groupPrev is the node before the current group.
//   1. Check that k nodes exist ahead (else leave the tail as is).
//   2. Reverse those k nodes in place (standard prev/cur reversal, prev starts at the node AFTER the group).
//   3. Reconnect: groupPrev -> new group head; the old group head is now the group's tail
//      and becomes groupPrev for the next round.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

ListNode* reverseKGroup(ListNode* head, int k) {
    ListNode dummy(0);
    dummy.next = head;
    ListNode* groupPrev = &dummy;
    while (true) {
        // find the k-th node of this group
        ListNode* kth = groupPrev;
        for (int i = 0; i < k && kth; i++) kth = kth->next;
        if (!kth) break;                         // fewer than k nodes left
        ListNode* groupNext = kth->next;

        // reverse the group; the first node will point to groupNext
        ListNode* prev = groupNext;
        ListNode* cur = groupPrev->next;
        while (cur != groupNext) {
            ListNode* nxt = cur->next;
            cur->next = prev;
            prev = cur;
            cur = nxt;
        }
        ListNode* oldFirst = groupPrev->next;    // becomes the tail of this group
        groupPrev->next = kth;                   // kth is the new first node
        groupPrev = oldFirst;
    }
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
    ListNode* a = reverseKGroup(build({1, 2, 3, 4, 5}), 2);
    cout << "expected 2 -> 1 -> 4 -> 3 -> 5 vs got " << toStr(a) << "\n";
    ListNode* b = reverseKGroup(build({1, 2, 3, 4, 5}), 3);
    cout << "expected 3 -> 2 -> 1 -> 4 -> 5 vs got " << toStr(b) << "\n";
    freeList(a); freeList(b);
    return 0;
}
