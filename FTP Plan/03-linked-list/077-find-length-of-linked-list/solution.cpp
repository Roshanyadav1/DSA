// #77 Find length of linked list
// Approach: walk from head to nullptr, counting nodes. A recursive version is shown too:
//           length(head) = 0 if head is null, else 1 + length(head->next).
// Time: O(n)   Space: O(1) iterative, O(n) recursive (call stack)
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

int lengthIterative(ListNode* head) {
    int count = 0;
    for (ListNode* cur = head; cur; cur = cur->next) count++;
    return count;
}

int lengthRecursive(ListNode* head) {
    if (!head) return 0;                       // empty list has length 0
    return 1 + lengthRecursive(head->next);    // this node + the rest
}

ListNode* build(const vector<int>& v) {
    ListNode dummy(0);
    ListNode* tail = &dummy;
    for (int x : v) { tail->next = new ListNode(x); tail = tail->next; }
    return dummy.next;
}
void freeList(ListNode* h) {
    while (h) { ListNode* n = h->next; delete h; h = n; }
}

int main() {
    ListNode* a = build({1, 2, 3, 4, 5});
    cout << "expected 5 vs got " << lengthIterative(a) << " (iterative), "
         << lengthRecursive(a) << " (recursive)\n";
    ListNode* b = build({});
    cout << "expected 0 vs got " << lengthIterative(b) << " (iterative), "
         << lengthRecursive(b) << " (recursive)\n";
    freeList(a); freeList(b);
    return 0;
}
