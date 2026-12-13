// #90 LRU Cache (linked list + hashmap)
// Approach: a doubly linked list keeps keys in recency order (most recent right after head),
//           and a hash map key -> node gives O(1) lookup. On get/put, move the node to the front;
//           when over capacity, evict the node just before the tail sentinel.
// Time: O(1) per get/put   Space: O(capacity)
#include <bits/stdc++.h>
using namespace std;

class LRUCache {
    struct Node {
        int key, val;
        Node* prev;
        Node* next;
        Node(int k, int v) : key(k), val(v), prev(nullptr), next(nullptr) {}
    };
    int cap;
    unordered_map<int, Node*> pos;   // key -> node in the list
    Node* head;                      // sentinel: head->next is MOST recently used
    Node* tail;                      // sentinel: tail->prev is LEAST recently used

    void unlink(Node* n) { n->prev->next = n->next; n->next->prev = n->prev; }
    void pushFront(Node* n) {
        n->next = head->next; n->prev = head;
        head->next->prev = n; head->next = n;
    }

public:
    explicit LRUCache(int capacity) : cap(capacity), head(new Node(0, 0)), tail(new Node(0, 0)) {
        head->next = tail;
        tail->prev = head;
    }
    ~LRUCache() {
        for (Node* p = head; p;) { Node* n = p->next; delete p; p = n; }
    }
    LRUCache(const LRUCache&) = delete;              // owning raw pointers: forbid copies
    LRUCache& operator=(const LRUCache&) = delete;

    int get(int key) {
        auto it = pos.find(key);
        if (it == pos.end()) return -1;
        Node* n = it->second;
        unlink(n); pushFront(n);                     // touched -> most recent
        return n->val;
    }

    void put(int key, int value) {
        auto it = pos.find(key);
        if (it != pos.end()) {                       // update existing key
            Node* n = it->second;
            n->val = value;
            unlink(n); pushFront(n);
            return;
        }
        if ((int)pos.size() == cap) {                // full: evict least recent
            Node* lru = tail->prev;
            unlink(lru);
            pos.erase(lru->key);                     // this is why nodes store the key
            delete lru;
        }
        Node* n = new Node(key, value);
        pushFront(n);
        pos[key] = n;
    }
};

int main() {
    LRUCache c(2);
    c.put(1, 1);
    c.put(2, 2);
    cout << "get(1): expected 1 vs got " << c.get(1) << "\n";    // order now: 1, 2
    c.put(3, 3);                                                  // evicts key 2
    cout << "get(2): expected -1 vs got " << c.get(2) << "\n";
    c.put(4, 4);                                                  // evicts key 1
    cout << "get(1): expected -1 vs got " << c.get(1) << "\n";
    cout << "get(3): expected 3 vs got " << c.get(3) << "\n";
    cout << "get(4): expected 4 vs got " << c.get(4) << "\n";
    return 0;
}
