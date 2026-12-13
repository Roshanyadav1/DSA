// #79 Add two numbers represented by linked lists
// Approach: digits are stored in REVERSE order (ones digit first), so we can add column by
//           column exactly like on paper, carrying into the next node.
// Time: O(max(m, n))   Space: O(max(m, n)) for the result list (O(1) extra)
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
    ListNode dummy(0);
    ListNode* tail = &dummy;
    int carry = 0;
    while (l1 || l2 || carry) {              // keep going while a final carry remains
        int sum = carry;
        if (l1) { sum += l1->val; l1 = l1->next; }
        if (l2) { sum += l2->val; l2 = l2->next; }
        carry = sum / 10;
        tail->next = new ListNode(sum % 10); // one digit per node
        tail = tail->next;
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
    // 342 + 465 = 807
    ListNode* a = build({2, 4, 3});
    ListNode* b = build({5, 6, 4});
    ListNode* s1 = addTwoNumbers(a, b);
    cout << "expected 7 -> 0 -> 8 vs got " << toStr(s1) << "\n";

    // 999 + 1 = 1000 (final carry creates a new node)
    ListNode* c = build({9, 9, 9});
    ListNode* d = build({1});
    ListNode* s2 = addTwoNumbers(c, d);
    cout << "expected 0 -> 0 -> 0 -> 1 vs got " << toStr(s2) << "\n";

    freeList(a); freeList(b); freeList(c); freeList(d); freeList(s1); freeList(s2);
    return 0;
}
