// Problem: Remove Nth Node From End of List (LeetCode 19)
// Approach: One pass. Dummy node + two pointers with a gap of n+1, so when `fast` falls off
//           the end, `slow` is the predecessor of the node to remove.
// Time: O(sz)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode dummy(0);
        dummy.next = head;                     // dummy handles removal of the head itself
        ListNode* fast = &dummy;
        ListNode* slow = &dummy;
        for (int i = 0; i <= n; i++) fast = fast->next;   // n+1 steps -> gap of n+1
        while (fast) {                         // move both until fast passes the tail
            fast = fast->next;
            slow = slow->next;
        }
        ListNode* target = slow->next;         // n-th node from the end
        slow->next = target->next;             // unlink it
        delete target;                         // free memory
        return dummy.next;                     // head may have changed
    }
};

// ---------- helpers for the demo ----------
static ListNode* build(const vector<int>& v) {
    ListNode dummy(0);
    ListNode* tail = &dummy;
    for (int x : v) { tail->next = new ListNode(x); tail = tail->next; }
    return dummy.next;
}
static void print(ListNode* h) {
    if (!h) { cout << "(empty)\n"; return; }
    for (; h; h = h->next) cout << h->val << (h->next ? " -> " : "\n");
}
static void freeList(ListNode* h) {
    while (h) { ListNode* n = h->next; delete h; h = n; }
}

int main() {
    Solution sol;
    ListNode* a = sol.removeNthFromEnd(build({1, 2, 3, 4, 5}), 2);
    print(a);                                  // expected 1 -> 2 -> 3 -> 5
    ListNode* b = sol.removeNthFromEnd(build({1}), 1);
    print(b);                                  // expected (empty)
    ListNode* c = sol.removeNthFromEnd(build({1, 2}), 2);
    print(c);                                  // expected 2
    freeList(a); freeList(b); freeList(c);
    return 0;
}
