// Problem: Middle of the Linked List (LeetCode 876)
// Approach: Fast & slow pointers - when fast reaches the end, slow is at the middle
//           (second middle for even length).
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    ListNode* middleNode(ListNode* head) {
        ListNode* slow = head;
        ListNode* fast = head;
        while (fast && fast->next) {     // check fast first (short-circuit avoids null deref)
            slow = slow->next;           // 1 step
            fast = fast->next->next;     // 2 steps
        }
        return slow;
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
    for (; h; h = h->next) cout << h->val << (h->next ? " -> " : "\n");
}
static void freeList(ListNode* h) {
    while (h) { ListNode* n = h->next; delete h; h = n; }
}

int main() {
    Solution sol;
    for (auto v : vector<vector<int>>{{1, 2, 3, 4, 5}, {1, 2, 3, 4, 5, 6}, {1}}) {
        ListNode* head = build(v);
        print(sol.middleNode(head));   // expected 3 -> 4 -> 5 | 4 -> 5 -> 6 | 1
        freeList(head);
    }
    return 0;
}
