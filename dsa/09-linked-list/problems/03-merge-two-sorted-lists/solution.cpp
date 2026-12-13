// Problem: Merge Two Sorted Lists (LeetCode 21)
// Approach: Dummy node + tail pointer; repeatedly attach the smaller head, then the leftovers.
// Time: O(n + m)   Space: O(1) (nodes are re-linked, not copied)
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        ListNode dummy(0);                 // fixed start of the merged list
        ListNode* tail = &dummy;           // last node of the merged list
        while (list1 && list2) {
            if (list1->val <= list2->val) {          // '<=' keeps equal keys stable
                tail->next = list1;
                list1 = list1->next;
            } else {
                tail->next = list2;
                list2 = list2->next;
            }
            tail = tail->next;
        }
        tail->next = list1 ? list1 : list2;          // attach whatever remains (already sorted)
        return dummy.next;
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
    ListNode* a = sol.mergeTwoLists(build({1, 2, 4}), build({1, 3, 4}));
    print(a);                                  // expected 1 -> 1 -> 2 -> 3 -> 4 -> 4
    ListNode* b = sol.mergeTwoLists(build({}), build({}));
    print(b);                                  // expected (empty)
    ListNode* c = sol.mergeTwoLists(build({}), build({0}));
    print(c);                                  // expected 0
    freeList(a); freeList(b); freeList(c);
    return 0;
}
