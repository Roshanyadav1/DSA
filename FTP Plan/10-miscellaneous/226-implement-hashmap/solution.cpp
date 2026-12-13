// #226 Implement HashMap
// Approach: Separate chaining. An array of M buckets (M prime), each a list of (key, value).
//           hash(key) = key mod M picks the bucket; put/get/remove scan only that bucket.
//           Resizes (doubles buckets, rehashes) when the load factor exceeds 0.75.
// Time    : O(1) average per operation (O(n) worst case if everything collides)
// Space   : O(M + n)
#include <bits/stdc++.h>
using namespace std;

class MyHashMap {
    vector<list<pair<int, int>>> buckets;
    size_t count = 0;

    size_t idx(int key) const {
        long long m = (long long)buckets.size();
        return (size_t)(((key % m) + m) % m);          // safe for negative keys too
    }

    void rehash() {
        vector<list<pair<int, int>>> old;
        old.swap(buckets);
        buckets.assign(old.size() * 2 + 1, {});         // grow (odd size spreads keys better)
        for (auto& b : old)
            for (auto& kv : b) buckets[idx(kv.first)].push_back(kv);
    }

public:
    explicit MyHashMap(size_t m = 10007) : buckets(m) {}

    void put(int key, int value) {
        auto& b = buckets[idx(key)];
        for (auto& kv : b)
            if (kv.first == key) { kv.second = value; return; }   // overwrite existing key
        b.push_back({key, value});
        if (++count * 4 > buckets.size() * 3) rehash();         // load factor > 0.75
    }

    int get(int key) const {
        for (auto& kv : buckets[idx(key)])
            if (kv.first == key) return kv.second;
        return -1;
    }

    void remove(int key) {
        auto& b = buckets[idx(key)];
        for (auto it = b.begin(); it != b.end(); ++it)
            if (it->first == key) { b.erase(it); --count; return; }
    }
};

int main() {
    MyHashMap mp;
    mp.put(1, 1);
    mp.put(2, 2);
    cout << "get(1):  expected 1  vs got " << mp.get(1) << "\n";
    cout << "get(3):  expected -1 vs got " << mp.get(3) << "\n";
    mp.put(2, 1);
    cout << "get(2):  expected 1  vs got " << mp.get(2) << "\n";
    mp.remove(2);
    cout << "get(2):  expected -1 vs got " << mp.get(2) << "\n";

    // Collisions and resizing with a tiny table
    MyHashMap small(3);
    for (int k = 0; k < 50; k++) small.put(k, k * 10);
    small.put(-7, 99);
    cout << "get(42): expected 420 vs got " << small.get(42) << "\n";
    cout << "get(-7): expected 99  vs got " << small.get(-7) << "\n";
    return 0;
}
