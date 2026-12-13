// #82 Check palindrome linked list
// Approach: find the middle (slow/fast), reverse the second half, compare it with the
//           first half node by node, then reverse it back to restore the input.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

ListNode* reverseList(ListNode* head) {
    ListNode* prev = nullptr;
    while (head) {
        ListNode* nxt = head->next;
        head->next = prev;
        prev = head;
        head = nxt;
    }
    return prev;
}

bool isPalindrome(ListNode* head) {
    if (!head || !head->next) return true;
    // 1. slow stops at the END of the first half (first middle for even length)
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast->next && fast->next->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    // 2. reverse the second half
    ListNode* second = reverseList(slow->next);
    // 3. compare; the second half is never longer than the first
    bool ok = true;
    for (ListNode *p = head, *q = second; q; p = p->next, q = q->next)
        if (p->val != q->val) { ok = false; break; }
    // 4. restore the original list
    slow->next = reverseList(second);
    return ok;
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
    cout << boolalpha;
    ListNode* a = build({1, 2, 2, 1});
    cout << "expected true vs got " << isPalindrome(a) << "\n";
    ListNode* b = build({1, 2, 3, 2, 1});
    cout << "expected true vs got " << isPalindrome(b) << "\n";
    ListNode* c = build({1, 2});
    cout << "expected false vs got " << isPalindrome(c) << "\n";
    freeList(a); freeList(b); freeList(c);
    return 0;
}
