// #81 Rotate linked list
// Approach: rotating right by k moves the last (k % n) nodes to the front.
//           Find length n and the tail, close the list into a ring, walk to the new tail
//           (n - k%n - 1 steps from head), and cut the ring after it.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

ListNode* rotateRight(ListNode* head, int k) {
    if (!head || !head->next || k == 0) return head;
    int n = 1;
    ListNode* tail = head;
    while (tail->next) { tail = tail->next; n++; }   // length and old tail
    k %= n;                                           // k can be much larger than n
    if (k == 0) return head;

    tail->next = head;                                // make it a ring
    ListNode* newTail = head;
    for (int i = 0; i < n - k - 1; i++) newTail = newTail->next;
    ListNode* newHead = newTail->next;
    newTail->next = nullptr;                          // break the ring
    return newHead;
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
    ListNode* a = rotateRight(build({1, 2, 3, 4, 5}), 2);
    cout << "expected 4 -> 5 -> 1 -> 2 -> 3 vs got " << toStr(a) << "\n";
    ListNode* b = rotateRight(build({0, 1, 2}), 4);   // 4 % 3 = 1
    cout << "expected 2 -> 0 -> 1 vs got " << toStr(b) << "\n";
    freeList(a); freeList(b);
    return 0;
}
