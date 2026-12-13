// #104 LRU Cache with deque + hashmap
// Approach: a doubly linked list (std::list) keeps keys in recency order, most recent at the
//           front. A hashmap maps key -> (value, iterator into the list), so we can find a node
//           and splice it to the front in O(1). On overflow, evict the list's back (LRU).
// Time    : O(1) average for get and put
// Space   : O(capacity)
#include <bits/stdc++.h>
using namespace std;

class LRUCache {
    int cap;
    list<int> order;                                         // front = most recently used key
    unordered_map<int, pair<int, list<int>::iterator>> mp;   // key -> {value, node in `order`}

    void touch(int key) {
        // move the existing node to the front without reallocating it
        order.splice(order.begin(), order, mp[key].second);
    }
public:
    explicit LRUCache(int capacity) : cap(capacity) {}

    int get(int key) {
        auto it = mp.find(key);
        if (it == mp.end()) return -1;
        touch(key);
        return it->second.first;
    }
    void put(int key, int value) {
        if (mp.count(key)) {             // update + mark as recent
            mp[key].first = value;
            touch(key);
            return;
        }
        if ((int)mp.size() == cap) {     // evict least recently used (list back)
            mp.erase(order.back());
            order.pop_back();
        }
        order.push_front(key);
        mp[key] = {value, order.begin()};
    }
};

int main() {
    LRUCache c(2);
    c.put(1, 1);
    c.put(2, 2);
    cout << "get(1): expected 1 vs got " << c.get(1) << "\n";
    c.put(3, 3);   // evicts key 2
    cout << "get(2): expected -1 vs got " << c.get(2) << "\n";
    c.put(4, 4);   // evicts key 1
    cout << "get(1): expected -1 vs got " << c.get(1) << "\n";
    cout << "get(3): expected 3 vs got " << c.get(3) << "\n";
    cout << "get(4): expected 4 vs got " << c.get(4) << "\n";
    return 0;
}
