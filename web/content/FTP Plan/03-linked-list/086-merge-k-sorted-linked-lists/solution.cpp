// #86 Merge K sorted linked lists
// Approach: min-heap holding the current head of each list. Pop the smallest, append it,
//           push its successor. (Divide-and-conquer pairwise merging is shown as an alternative.)
// Time: O(N log k), N = total nodes, k = number of lists   Space: O(k) heap
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

ListNode* mergeKLists(vector<ListNode*>& lists) {
    auto cmp = [](ListNode* a, ListNode* b) { return a->val > b->val; };   // min-heap by val
    priority_queue<ListNode*, vector<ListNode*>, decltype(cmp)> pq(cmp);
    for (ListNode* h : lists) if (h) pq.push(h);   // skip empty lists

    ListNode dummy(0);
    ListNode* tail = &dummy;
    while (!pq.empty()) {
        ListNode* node = pq.top(); pq.pop();
        tail->next = node;
        tail = node;
        if (node->next) pq.push(node->next);       // its successor competes next
    }
    tail->next = nullptr;
    return dummy.next;
}

// Alternative: merge lists in pairs, like merge sort. Also O(N log k), no heap needed.
ListNode* mergeTwo(ListNode* a, ListNode* b) {
    ListNode dummy(0);
    ListNode* t = &dummy;
    while (a && b) {
        if (a->val <= b->val) { t->next = a; a = a->next; }
        else                  { t->next = b; b = b->next; }
        t = t->next;
    }
    t->next = a ? a : b;
    return dummy.next;
}
ListNode* mergeKDivide(vector<ListNode*> lists) {
    if (lists.empty()) return nullptr;
    for (size_t step = 1; step < lists.size(); step *= 2)
        for (size_t i = 0; i + step < lists.size(); i += 2 * step)
            lists[i] = mergeTwo(lists[i], lists[i + step]);
    return lists[0];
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
    vector<ListNode*> lists = {build({1, 4, 5}), build({1, 3, 4}), build({2, 6})};
    ListNode* r1 = mergeKLists(lists);
    cout << "expected 1 -> 1 -> 2 -> 3 -> 4 -> 4 -> 5 -> 6 vs got " << toStr(r1) << "\n";

    ListNode* r2 = mergeKDivide({build({1, 4, 5}), build({1, 3, 4}), build({2, 6})});
    cout << "expected 1 -> 1 -> 2 -> 3 -> 4 -> 4 -> 5 -> 6 vs got " << toStr(r2) << " (divide & conquer)\n";

    vector<ListNode*> none = {nullptr, nullptr};
    cout << "expected (empty) vs got " << toStr(mergeKLists(none)) << "\n";
    freeList(r1); freeList(r2);
    return 0;
}
