// #89 Detect and remove loop
// Approach: Floyd's algorithm in three phases.
//   1. slow (1 step) and fast (2 steps) meet somewhere inside the loop, if one exists.
//   2. Reset slow to head; move both 1 step at a time: they meet at the loop START.
//      (distance head->start equals distance meet->start going around the loop)
//   3. Walk from the start around the loop to the node whose next is the start; set its next to null.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

// Returns true if a loop was found (and removed).
bool removeLoop(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;
    bool found = false;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) { found = true; break; }
    }
    if (!found) return false;

    slow = head;
    while (slow != fast) { slow = slow->next; fast = fast->next; }   // both land on loop start
    ListNode* start = slow;

    ListNode* last = start;
    while (last->next != start) last = last->next;   // last node of the loop
    last->next = nullptr;                            // break the loop
    return true;
}

string toStr(ListNode* h) {          // safe only after the loop is removed
    if (!h) return "(empty)";
    string s;
    for (; h; h = h->next) s += to_string(h->val) + (h->next ? " -> " : "");
    return s;
}

// Build list; tail connects back to index pos (pos = -1: no loop).
ListNode* build(const vector<int>& v, int pos) {
    vector<ListNode*> nodes;
    for (int x : v) nodes.push_back(new ListNode(x));
    for (size_t i = 0; i + 1 < nodes.size(); i++) nodes[i]->next = nodes[i + 1];
    if (pos >= 0) nodes.back()->next = nodes[pos];
    return nodes[0];
}
void freeList(ListNode* h) {
    while (h) { ListNode* n = h->next; delete h; h = n; }
}

int main() {
    cout << boolalpha;
    ListNode* a = build({1, 3, 4, 2}, 1);            // 2 -> back to 3
    bool r1 = removeLoop(a);
    cout << "expected true, 1 -> 3 -> 4 -> 2 vs got " << r1 << ", " << toStr(a) << "\n";

    ListNode* b = build({1, 2, 3}, 0);               // whole list is a loop (start = head)
    bool r2 = removeLoop(b);
    cout << "expected true, 1 -> 2 -> 3 vs got " << r2 << ", " << toStr(b) << "\n";

    ListNode* c = build({1, 8, 3, 4}, -1);           // no loop
    bool r3 = removeLoop(c);
    cout << "expected false, 1 -> 8 -> 3 -> 4 vs got " << r3 << ", " << toStr(c) << "\n";
    freeList(a); freeList(b); freeList(c);           // loops are gone, so plain free is safe
    return 0;
}
