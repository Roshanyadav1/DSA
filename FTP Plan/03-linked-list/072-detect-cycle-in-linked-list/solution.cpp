// #72 Detect cycle in linked list
// Approach: Floyd's tortoise and hare. slow moves 1 step, fast moves 2 steps.
//           If there is a cycle, fast laps slow and they meet; otherwise fast hits nullptr.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

bool hasCycle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast && fast->next) {        // fast needs two valid steps
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return true;  // pointers met inside the loop
    }
    return false;                       // fast fell off the end -> no cycle
}

// Build a list from v; if pos >= 0, connect the tail back to the node at index pos.
ListNode* build(const vector<int>& v, int pos, vector<ListNode*>& nodes) {
    nodes.clear();
    for (int x : v) nodes.push_back(new ListNode(x));
    for (size_t i = 0; i + 1 < nodes.size(); i++) nodes[i]->next = nodes[i + 1];
    if (pos >= 0 && !nodes.empty()) nodes.back()->next = nodes[pos];
    return nodes.empty() ? nullptr : nodes[0];
}
void freeAll(vector<ListNode*>& nodes) {   // free by array, so the cycle does not matter
    for (ListNode* n : nodes) delete n;
    nodes.clear();
}

int main() {
    vector<ListNode*> nodes;
    cout << boolalpha;

    ListNode* a = build({3, 2, 0, -4}, 1, nodes);   // tail -4 points back to 2
    cout << "expected true vs got " << hasCycle(a) << "\n";
    freeAll(nodes);

    ListNode* b = build({1, 2, 3}, -1, nodes);      // no cycle
    cout << "expected false vs got " << hasCycle(b) << "\n";
    freeAll(nodes);

    ListNode* c = build({1}, 0, nodes);             // single node pointing to itself
    cout << "expected true vs got " << hasCycle(c) << "\n";
    freeAll(nodes);
    return 0;
}
