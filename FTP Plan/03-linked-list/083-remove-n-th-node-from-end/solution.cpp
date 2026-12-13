// #83 Remove N-th node from end
// Approach: dummy node + two pointers with a gap of n. Move fast n+1 steps ahead of slow
//           (both starting at dummy); when fast is null, slow is just BEFORE the target.
// Time: O(L) one pass   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

ListNode* removeNthFromEnd(ListNode* head, int n) {
    ListNode dummy(0);
    dummy.next = head;                       // dummy handles "remove the head" uniformly
    ListNode* fast = &dummy;
    ListNode* slow = &dummy;
    for (int i = 0; i <= n; i++) fast = fast->next;   // gap of n+1 nodes
    while (fast) { fast = fast->next; slow = slow->next; }
    ListNode* target = slow->next;
    slow->next = target->next;               // unlink
    delete target;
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
    ListNode* a = removeNthFromEnd(build({1, 2, 3, 4, 5}), 2);
    cout << "expected 1 -> 2 -> 3 -> 5 vs got " << toStr(a) << "\n";
    ListNode* b = removeNthFromEnd(build({1}), 1);
    cout << "expected (empty) vs got " << toStr(b) << "\n";
    ListNode* c = removeNthFromEnd(build({1, 2}), 2);   // remove the head
    cout << "expected 2 vs got " << toStr(c) << "\n";
    freeList(a); freeList(b); freeList(c);
    return 0;
}
