// #191 Clone graph
// Approach: BFS over the original with a map original -> clone; the map is both the visited set
//           and the lookup used to wire up neighbour pointers.
// Time: O(V + E)   Space: O(V)
#include <bits/stdc++.h>
using namespace std;

class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node(int v) : val(v) {}
};

Node* cloneGraph(Node* node) {
    if (!node) return nullptr;
    unordered_map<Node*, Node*> copies;
    copies[node] = new Node(node->val);
    queue<Node*> q;
    q.push(node);
    while (!q.empty()) {
        Node* u = q.front(); q.pop();
        for (Node* v : u->neighbors) {
            if (!copies.count(v)) {                     // first time seeing v: make its clone
                copies[v] = new Node(v->val);
                q.push(v);
            }
            copies[u]->neighbors.push_back(copies[v]);  // wire clone(u) -> clone(v)
        }
    }
    return copies[node];
}

// Serialize as adjacency list ordered by val, and collect node pointers
string serialize(Node* start, unordered_set<Node*>& seen) {
    map<int, Node*> byVal;
    queue<Node*> q;
    q.push(start); seen.insert(start);
    while (!q.empty()) {
        Node* u = q.front(); q.pop();
        byVal[u->val] = u;
        for (Node* v : u->neighbors) if (seen.insert(v).second) q.push(v);
    }
    string s = "[";
    bool first = true;
    for (auto& [val, u] : byVal) {
        s += first ? "[" : ",[";
        first = false;
        for (size_t i = 0; i < u->neighbors.size(); i++) s += (i ? "," : "") + to_string(u->neighbors[i]->val);
        s += "]";
    }
    return s + "]";
}

int main() {
    vector<Node*> n(5);
    for (int i = 1; i <= 4; i++) n[i] = new Node(i);
    n[1]->neighbors = {n[2], n[4]};
    n[2]->neighbors = {n[1], n[3]};
    n[3]->neighbors = {n[2], n[4]};
    n[4]->neighbors = {n[1], n[3]};

    Node* c = cloneGraph(n[1]);
    unordered_set<Node*> origSeen, cloneSeen;
    string a = serialize(n[1], origSeen), b = serialize(c, cloneSeen);
    bool disjoint = true;
    for (Node* p : cloneSeen) if (origSeen.count(p)) disjoint = false;   // no shared pointers
    cout << "expected " << a << " vs got " << b << "\n";
    cout << boolalpha << "deep copy (no shared nodes): expected true vs got " << disjoint << "\n";
    cout << "null input: expected true vs got " << (cloneGraph(nullptr) == nullptr) << "\n";

    for (int i = 1; i <= 4; i++) delete n[i];
    for (Node* p : cloneSeen) delete p;
    return 0;
}
