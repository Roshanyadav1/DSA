// #238 Design Twitter
// Approach: Per-user tweet lists stamped with a global time, plus a follow set per user.
//           News feed = k-way merge: max-heap seeded with each candidate user's newest tweet;
//           pop 10 times, each time pushing that user's next-older tweet.
// Time    : post/follow/unfollow O(1) avg; getNewsFeed O(F + 10 log F), F = followees
// Space   : O(users + tweets + follow edges)
#include <bits/stdc++.h>
using namespace std;

class Twitter {
    int time = 0;                                             // global, increasing timestamp
    unordered_map<int, vector<pair<int, int>>> tweets;        // user -> [(time, tweetId)]
    unordered_map<int, unordered_set<int>> following;         // user -> followees

public:
    void postTweet(int userId, int tweetId) { tweets[userId].push_back({time++, tweetId}); }

    vector<int> getNewsFeed(int userId) {
        // heap entry: (time, tweetId, user, index in that user's list)
        priority_queue<tuple<int, int, int, int>> pq;
        auto seed = [&](int u) {
            auto it = tweets.find(u);
            if (it != tweets.end() && !it->second.empty()) {
                int i = (int)it->second.size() - 1;              // newest tweet of u
                pq.push({it->second[i].first, it->second[i].second, u, i});
            }
        };
        seed(userId);
        for (int f : following[userId]) seed(f);

        vector<int> feed;
        while (!pq.empty() && feed.size() < 10) {
            auto [t, id, u, i] = pq.top();
            pq.pop();
            feed.push_back(id);
            if (i > 0) {                                         // advance to u's older tweet
                auto& prev = tweets[u][i - 1];
                pq.push({prev.first, prev.second, u, i - 1});
            }
        }
        return feed;
    }

    void follow(int followerId, int followeeId) {
        if (followerId != followeeId) following[followerId].insert(followeeId);  // self added anyway
    }
    void unfollow(int followerId, int followeeId) { following[followerId].erase(followeeId); }
};

string show(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    Twitter tw;
    tw.postTweet(1, 5);
    cout << "feed(1): expected [5]   vs got " << show(tw.getNewsFeed(1)) << "\n";
    tw.follow(1, 2);
    tw.postTweet(2, 6);
    cout << "feed(1): expected [6,5] vs got " << show(tw.getNewsFeed(1)) << "\n";
    tw.unfollow(1, 2);
    cout << "feed(1): expected [5]   vs got " << show(tw.getNewsFeed(1)) << "\n";

    // more than 10 tweets -> only the 10 newest
    Twitter t2;
    for (int i = 1; i <= 12; i++) t2.postTweet(i % 2 ? 1 : 3, i);   // odd ids by 1, even by 3
    t2.follow(1, 3);
    cout << "feed(1): expected [12,11,10,9,8,7,6,5,4,3] vs got " << show(t2.getNewsFeed(1)) << "\n";
    return 0;
}
