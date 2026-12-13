// #105 Implement LFU Cache
// Approach: key -> {value, freq, iterator}; freq -> list of keys (front = most recent).
//           Track minFreq. On access, move the key from list[f] to list[f+1]; if list[minFreq]
//           became empty, minFreq++. On overflow, evict the BACK of list[minFreq] (least recent
//           among the least frequent). A brand-new key always resets minFreq to 1.
// Time    : O(1) average for get and put
// Space   : O(capacity)
#include <bits/stdc++.h>
using namespace std;

class LFUCache {
    struct Node { int val, freq; list<int>::iterator it; };
    int cap, minFreq = 0;
    unordered_map<int, Node> keys;            // key -> node info
    unordered_map<int, list<int>> buckets;    // freq -> keys with that freq, most recent at front

    void bump(int key) {
        Node& nd = keys[key];
        buckets[nd.freq].erase(nd.it);                        // leave old frequency bucket
        if (buckets[nd.freq].empty()) {
            buckets.erase(nd.freq);
            if (minFreq == nd.freq) minFreq++;                // it was the only min-freq key
        }
        nd.freq++;
        buckets[nd.freq].push_front(key);
        nd.it = buckets[nd.freq].begin();
    }
public:
    explicit LFUCache(int capacity) : cap(capacity) {}

    int get(int key) {
        if (!keys.count(key)) return -1;
        bump(key);
        return keys[key].val;
    }
    void put(int key, int value) {
        if (cap == 0) return;
        if (keys.count(key)) {
            keys[key].val = value;
            bump(key);
            return;
        }
        if ((int)keys.size() == cap) {
            int victim = buckets[minFreq].back();             // LRU among least frequent
            buckets[minFreq].pop_back();
            if (buckets[minFreq].empty()) buckets.erase(minFreq);
            keys.erase(victim);
        }
        minFreq = 1;                                          // new key has freq 1
        buckets[1].push_front(key);
        keys[key] = {value, 1, buckets[1].begin()};
    }
};

int main() {
    LFUCache c(2);
    c.put(1, 1);
    c.put(2, 2);
    cout << "get(1): expected 1 vs got " << c.get(1) << "\n";    // f1=2
    c.put(3, 3);                                                   // evicts 2 (freq 1)
    cout << "get(2): expected -1 vs got " << c.get(2) << "\n";
    cout << "get(3): expected 3 vs got " << c.get(3) << "\n";    // f3=2
    c.put(4, 4);                                                   // tie f=2: evicts LRU key 1
    cout << "get(1): expected -1 vs got " << c.get(1) << "\n";
    cout << "get(3): expected 3 vs got " << c.get(3) << "\n";
    cout << "get(4): expected 4 vs got " << c.get(4) << "\n";
    return 0;
}
