// #73 Find middle of linked list
// Approach: slow/fast pointers. When fast reaches the end, slow has covered half the distance.
//           For even length this returns the SECOND middle (LeetCode 876 convention).
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

ListNode* middleNode(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast && fast->next) {   // use (fast->next && fast->next->next) for the FIRST middle
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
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
    cout << "expected 3 vs got " << middleNode(a)->val << "\n";
    ListNode* b = build({1, 2, 3, 4, 5, 6});
    cout << "expected 4 vs got " << middleNode(b)->val << "\n";
    ListNode* c = build({7});
    cout << "expected 7 vs got " << middleNode(c)->val << "\n";
    freeList(a); freeList(b); freeList(c);
    return 0;
}
