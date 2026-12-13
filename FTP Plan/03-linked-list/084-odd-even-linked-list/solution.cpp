// #84 Odd-Even linked list
// Approach: group nodes by POSITION (1st, 3rd, 5th... then 2nd, 4th...). Keep two chains,
//           odd and even, weaving through the list; finally attach the even chain after odd.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

ListNode* oddEvenList(ListNode* head) {
    if (!head) return head;
    ListNode* odd = head;
    ListNode* even = head->next;
    ListNode* evenHead = even;               // remember where the even chain starts
    while (even && even->next) {
        odd->next = even->next;              // next odd is after the current even
        odd = odd->next;
        even->next = odd->next;              // next even is after the new odd
        even = even->next;
    }
    odd->next = evenHead;                    // stitch: odds then evens
    return head;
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
    ListNode* a = oddEvenList(build({1, 2, 3, 4, 5}));
    cout << "expected 1 -> 3 -> 5 -> 2 -> 4 vs got " << toStr(a) << "\n";
    ListNode* b = oddEvenList(build({2, 1, 3, 5, 6, 4, 7}));
    cout << "expected 2 -> 3 -> 6 -> 7 -> 1 -> 5 -> 4 vs got " << toStr(b) << "\n";
    freeList(a); freeList(b);
    return 0;
}
