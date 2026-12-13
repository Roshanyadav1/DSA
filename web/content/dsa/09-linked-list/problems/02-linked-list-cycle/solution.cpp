// Problem: Linked List Cycle (LeetCode 141)
// Approach: Floyd's tortoise & hare - slow moves 1, fast moves 2; they meet iff a cycle exists.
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
    bool hasCycle(ListNode* head) {
        ListNode* slow = head;
        ListNode* fast = head;
        while (fast && fast->next) {        // fast can take two steps safely
            slow = slow->next;              // 1 step
            fast = fast->next->next;        // 2 steps
            if (slow == fast) return true;  // compare addresses, not values
        }
        return false;                       // fast hit the end -> no cycle
    }
};

// Build a list from values; connect tail to node at index pos (-1 = no cycle).
// All created nodes are returned in `nodes` so main() can free them safely even with a cycle.
static ListNode* build(const vector<int>& v, int pos, vector<ListNode*>& nodes) {
    nodes.clear();
    for (int x : v) nodes.push_back(new ListNode(x));
    for (size_t i = 0; i + 1 < nodes.size(); i++) nodes[i]->next = nodes[i + 1];
    if (pos >= 0 && !nodes.empty()) nodes.back()->next = nodes[pos];
    return nodes.empty() ? nullptr : nodes[0];
}

int main() {
    Solution sol;
    vector<ListNode*> nodes;
    cout << boolalpha;

    cout << sol.hasCycle(build({3, 2, 0, -4}, 1, nodes)) << "\n";  // expected true
    for (auto p : nodes) delete p;

    cout << sol.hasCycle(build({1, 2}, 0, nodes)) << "\n";         // expected true
    for (auto p : nodes) delete p;

    cout << sol.hasCycle(build({1}, -1, nodes)) << "\n";           // expected false
    for (auto p : nodes) delete p;
    return 0;
}
