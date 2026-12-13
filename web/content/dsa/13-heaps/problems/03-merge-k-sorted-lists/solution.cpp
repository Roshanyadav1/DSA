// Problem : Merge k Sorted Lists (LeetCode 23)
// Approach: Min-heap of the current head of each list; repeatedly pop the smallest node,
//           append it to the result and push its successor.
// Time    : O(N log k)  (N = total nodes, k = number of lists)
// Space   : O(k) for the heap
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        // comparator returns true when a should be BELOW b -> smaller val ends on top (min-heap)
        auto cmp = [](ListNode* a, ListNode* b) { return a->val > b->val; };
        priority_queue<ListNode*, vector<ListNode*>, decltype(cmp)> pq(cmp);
        for (ListNode* head : lists)
            if (head) pq.push(head);                 // skip empty lists

        ListNode dummy(0);                           // dummy head simplifies appending
        ListNode* tail = &dummy;
        while (!pq.empty()) {
            ListNode* node = pq.top(); pq.pop();     // smallest current head
            tail->next = node;
            tail = node;
            if (node->next) pq.push(node->next);     // its list's new head joins the heap
        }
        tail->next = nullptr;
        return dummy.next;
    }
};

void printList(ListNode* head) {
    cout << "[";
    for (ListNode* p = head; p; p = p->next) cout << p->val << (p->next ? "," : "");
    cout << "]\n";
}

void freeList(ListNode* head) {
    while (head) { ListNode* nx = head->next; delete head; head = nx; }
}

int main() {
    Solution sol;

    // Example 1: build the three lists by hand
    // a: 1 -> 4 -> 5
    ListNode* a = new ListNode(1);
    a->next = new ListNode(4);
    a->next->next = new ListNode(5);
    // b: 1 -> 3 -> 4
    ListNode* b = new ListNode(1);
    b->next = new ListNode(3);
    b->next->next = new ListNode(4);
    // c: 2 -> 6
    ListNode* c = new ListNode(2);
    c->next = new ListNode(6);

    vector<ListNode*> lists = {a, b, c};
    ListNode* merged = sol.mergeKLists(lists);
    cout << "Example 1: "; printList(merged);      // [1,1,2,3,4,4,5,6]
    freeList(merged);

    // Example 2: no lists
    vector<ListNode*> empty;
    cout << "Example 2: "; printList(sol.mergeKLists(empty));   // []

    // Example 3: one empty list
    vector<ListNode*> oneEmpty = {nullptr};
    cout << "Example 3: "; printList(sol.mergeKLists(oneEmpty)); // []
    return 0;
}
