// #75 Remove duplicates from sorted linked list
// Approach: the list is sorted, so duplicates are adjacent. Walk with one pointer;
//           while the next node has the same value, unlink (and delete) it.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

ListNode* deleteDuplicates(ListNode* head) {
    ListNode* cur = head;
    while (cur && cur->next) {
        if (cur->next->val == cur->val) {
            ListNode* dup = cur->next;
            cur->next = dup->next;     // skip the duplicate
            delete dup;                // and free it
            // do NOT advance cur: the new next may be another duplicate
        } else {
            cur = cur->next;
        }
    }
    return head;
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
    ListNode* a = deleteDuplicates(build({1, 1, 2, 3, 3, 3}));
    cout << "expected 1 -> 2 -> 3 vs got " << toStr(a) << "\n";
    ListNode* b = deleteDuplicates(build({5, 5, 5}));
    cout << "expected 5 vs got " << toStr(b) << "\n";
    ListNode* c = deleteDuplicates(build({}));
    cout << "expected (empty) vs got " << toStr(c) << "\n";
    freeList(a); freeList(b); freeList(c);
    return 0;
}
