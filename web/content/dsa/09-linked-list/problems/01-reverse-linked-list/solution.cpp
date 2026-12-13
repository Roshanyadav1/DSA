// Problem: Reverse Linked List (LeetCode 206)
// Approach: Iterative three-pointer reversal (prev, cur, nxt). Recursive version included.
// Time: O(n)   Space: O(1) iterative, O(n) recursive (call stack)
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        ListNode* prev = nullptr;
        ListNode* cur = head;
        while (cur) {
            ListNode* nxt = cur->next;   // 1. save the rest of the list
            cur->next = prev;            // 2. reverse this link
            prev = cur;                  // 3. advance prev
            cur = nxt;                   // 4. advance cur
        }
        return prev;                     // old tail is the new head
    }

    ListNode* reverseListRecursive(ListNode* head) {
        if (!head || !head->next) return head;             // empty or single node
        ListNode* newHead = reverseListRecursive(head->next);
        head->next->next = head;                           // next node points back to head
        head->next = nullptr;                              // head becomes the tail
        return newHead;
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
    ListNode* a = sol.reverseList(build({1, 2, 3, 4, 5}));
    print(a);                                   // expected 5 -> 4 -> 3 -> 2 -> 1
    ListNode* b = sol.reverseListRecursive(build({1, 2}));
    print(b);                                   // expected 2 -> 1
    ListNode* c = sol.reverseList(build({}));
    print(c);                                   // expected (empty)
    freeList(a); freeList(b); freeList(c);
    return 0;
}
