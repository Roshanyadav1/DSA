// Problem : Clone Graph (LeetCode 133)
// Approach: BFS over the original graph with a hashmap original -> copy. The map is both the
//           visited set and the lookup used to wire up neighbour pointers. DFS version included.
// Time    : O(V + E)
// Space   : O(V)
#include <bits/stdc++.h>
using namespace std;

class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node(int v) : val(v) {}
};

class Solution {
    unordered_map<Node*, Node*> memo;          // used by the DFS version

    Node* dfs(Node* u) {
        if (memo.count(u)) return memo[u];     // already copied (handles cycles)
        Node* copy = new Node(u->val);
        memo[u] = copy;                        // register BEFORE recursing into neighbours
        for (Node* v : u->neighbors) copy->neighbors.push_back(dfs(v));
        return copy;
    }

public:
    Node* cloneGraph(Node* node) {
        if (!node) return nullptr;
        unordered_map<Node*, Node*> copies;    // original -> clone
        copies[node] = new Node(node->val);
        queue<Node*> q;
        q.push(node);
        while (!q.empty()) {
            Node* u = q.front(); q.pop();
            for (Node* v : u->neighbors) {
                if (!copies.count(v)) {        // first time we see v: create its clone
                    copies[v] = new Node(v->val);
                    q.push(v);
                }
                copies[u]->neighbors.push_back(copies[v]);   // wire clone(u) -> clone(v)
            }
        }
        return copies[node];
    }

    Node* cloneGraphDFS(Node* node) {
        memo.clear();
        return node ? dfs(node) : nullptr;
    }
};

// Collect every node reachable from start (BFS), sorted by value
vector<Node*> allNodes(Node* start) {
    vector<Node*> out;
    if (!start) return out;
    unordered_set<Node*> seen{start};
    queue<Node*> q;
    q.push(start);
    while (!q.empty()) {
        Node* u = q.front(); q.pop();
        out.push_back(u);
        for (Node* v : u->neighbors)
            if (seen.insert(v).second) q.push(v);
    }
    sort(out.begin(), out.end(), [](Node* a, Node* b) { return a->val < b->val; });
    return out;
}

// Print in LeetCode adjacency-list format, e.g. [[2,4],[1,3],[2,4],[1,3]]
void printGraph(Node* start) {
    vector<Node*> nodes = allNodes(start);
    cout << "[";
    for (size_t i = 0; i < nodes.size(); i++) {
        cout << "[";
        for (size_t j = 0; j < nodes[i]->neighbors.size(); j++)
            cout << nodes[i]->neighbors[j]->val << (j + 1 < nodes[i]->neighbors.size() ? "," : "");
        cout << "]" << (i + 1 < nodes.size() ? "," : "");
    }
    cout << "]";
}

// True if no node of the clone is also a node of the original
bool isDeepCopy(Node* original, Node* clone) {
    vector<Node*> a = allNodes(original), b = allNodes(clone);
    unordered_set<Node*> orig(a.begin(), a.end());
    for (Node* n : b) if (orig.count(n)) return false;
    return a.size() == b.size();
}

void freeGraph(Node* start) {
    for (Node* n : allNodes(start)) delete n;
}

int main() {
    Solution sol;
    cout << boolalpha;

    /*
       Example 1:   1 ----- 2
                    |       |
                    4 ----- 3
    */
    Node* n1 = new Node(1);
    Node* n2 = new Node(2);
    Node* n3 = new Node(3);
    Node* n4 = new Node(4);
    n1->neighbors = {n2, n4};
    n2->neighbors = {n1, n3};
    n3->neighbors = {n2, n4};
    n4->neighbors = {n1, n3};

    Node* c1 = sol.cloneGraph(n1);
    cout << "Example 1 (BFS): "; printGraph(c1);                     // [[2,4],[1,3],[2,4],[1,3]]
    cout << "  deep copy? " << isDeepCopy(n1, c1) << "\n";           // true
    Node* c2 = sol.cloneGraphDFS(n1);
    cout << "Example 1 (DFS): "; printGraph(c2);                     // [[2,4],[1,3],[2,4],[1,3]]
    cout << "  deep copy? " << isDeepCopy(n1, c2) << "\n";           // true

    // Example 2: single node, no neighbours
    Node* solo = new Node(1);
    Node* cs = sol.cloneGraph(solo);
    cout << "Example 2: "; printGraph(cs); cout << "\n";            // [[]]

    // Example 3: empty graph
    cout << "Example 3: " << (sol.cloneGraph(nullptr) == nullptr ? "[]" : "not null") << "\n";  // []

    freeGraph(n1); freeGraph(c1); freeGraph(c2); freeGraph(solo); freeGraph(cs);
    return 0;
}
