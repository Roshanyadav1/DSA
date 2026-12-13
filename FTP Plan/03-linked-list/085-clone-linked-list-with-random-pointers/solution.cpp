// #85 Clone linked list with random pointers
// Approach: interleaving trick (no hash map).
//   1. Insert each copy right after its original: A -> A' -> B -> B' ...
//   2. copy->random = original->random->next  (the copy of the random target sits right after it)
//   3. Unweave the two lists, restoring the original.
// Time: O(n)   Space: O(1) extra (besides the output)
#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    Node* next;
    Node* random;
    Node(int x) : val(x), next(nullptr), random(nullptr) {}
};

Node* copyRandomList(Node* head) {
    if (!head) return nullptr;
    // 1. interleave copies
    for (Node* cur = head; cur; cur = cur->next->next) {
        Node* copy = new Node(cur->val);
        copy->next = cur->next;
        cur->next = copy;
    }
    // 2. set random pointers of copies
    for (Node* cur = head; cur; cur = cur->next->next)
        cur->next->random = cur->random ? cur->random->next : nullptr;
    // 3. separate the lists
    Node* copyHead = head->next;
    for (Node* cur = head; cur; cur = cur->next) {
        Node* copy = cur->next;
        cur->next = copy->next;                            // restore original link
        copy->next = copy->next ? copy->next->next : nullptr;   // link copy to next copy
    }
    return copyHead;
}

// Print as [val, randomIndex] pairs (null when random is null).
string toStr(Node* head) {
    vector<Node*> nodes;
    for (Node* p = head; p; p = p->next) nodes.push_back(p);
    string s;
    for (Node* p : nodes) {
        string r = "null";
        if (p->random) r = to_string(find(nodes.begin(), nodes.end(), p->random) - nodes.begin());
        s += "[" + to_string(p->val) + "," + r + "]";
    }
    return s;
}
void freeList(Node* h) {
    while (h) { Node* n = h->next; delete h; h = n; }
}

int main() {
    // [[7,null],[13,0],[11,4],[10,2],[1,0]]
    vector<int> vals = {7, 13, 11, 10, 1};
    vector<int> rnd  = {-1, 0, 4, 2, 0};
    vector<Node*> nodes;
    for (int v : vals) nodes.push_back(new Node(v));
    for (size_t i = 0; i + 1 < nodes.size(); i++) nodes[i]->next = nodes[i + 1];
    for (size_t i = 0; i < nodes.size(); i++) if (rnd[i] >= 0) nodes[i]->random = nodes[rnd[i]];

    Node* clone = copyRandomList(nodes[0]);
    cout << "expected [7,null][13,0][11,4][10,2][1,0] vs got " << toStr(clone) << "\n";
    cout << "original intact: " << toStr(nodes[0]) << "\n";

    bool independent = true;                       // no clone node may be an original node
    for (Node* p = clone; p; p = p->next)
        if (find(nodes.begin(), nodes.end(), p) != nodes.end()) independent = false;
    cout << "expected deep copy: true vs got " << boolalpha << independent << "\n";

    freeList(clone); freeList(nodes[0]);
    return 0;
}
