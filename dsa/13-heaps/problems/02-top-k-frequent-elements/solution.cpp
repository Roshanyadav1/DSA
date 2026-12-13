// Problem : Top K Frequent Elements (LeetCode 347)
// Approach: Count with a hashmap, then keep a min-heap (by count) of size k.
//           Bucket-sort version (O(n)) included as well.
// Time    : O(n + m log k) heap, O(n) bucket   (m = number of distinct values)
// Space   : O(m + k) heap, O(n) bucket
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> topKFrequent(const vector<int>& nums, int k) {
        unordered_map<int, int> cnt;
        for (int x : nums) cnt[x]++;                          // value -> frequency

        // min-heap of (count, value): least frequent of the current top-k sits on top
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        for (auto& [value, c] : cnt) {
            pq.push({c, value});
            if ((int)pq.size() > k) pq.pop();                 // evict the least frequent
        }
        vector<int> res;
        while (!pq.empty()) {
            res.push_back(pq.top().second);
            pq.pop();
        }
        reverse(res.begin(), res.end());                       // most frequent first (optional)
        return res;
    }

    vector<int> topKFrequentBucket(const vector<int>& nums, int k) {
        unordered_map<int, int> cnt;
        for (int x : nums) cnt[x]++;
        int n = nums.size();
        vector<vector<int>> bucket(n + 1);                     // bucket[f] = values with frequency f
        for (auto& [value, c] : cnt) bucket[c].push_back(value);
        vector<int> res;
        for (int f = n; f >= 1 && (int)res.size() < k; f--)   // highest frequency first
            for (int v : bucket[f])
                if ((int)res.size() < k) res.push_back(v);
        return res;
    }
};

// Sort before printing so the output is deterministic (answer order doesn't matter)
void print(vector<int> v) {
    sort(v.begin(), v.end());
    cout << "[";
    for (size_t i = 0; i < v.size(); i++) cout << v[i] << (i + 1 < v.size() ? "," : "");
    cout << "]";
}

int main() {
    Solution sol;
    vector<vector<int>> inputs = {{1, 1, 1, 2, 2, 3}, {1}, {4, 4, 5, 5, 5, 6, 7, 7, 7, 7}};
    vector<int> ks = {2, 1, 2};
    for (size_t i = 0; i < inputs.size(); i++) {
        cout << "Example " << i + 1 << ": heap = ";
        print(sol.topKFrequent(inputs[i], ks[i]));
        cout << ", bucket = ";
        print(sol.topKFrequentBucket(inputs[i], ks[i]));
        cout << "\n";
    }
    // Expected (sorted): [1,2]  [1]  [5,7]
    return 0;
}
