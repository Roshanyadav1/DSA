---
title: "Design Twitter"
number: 238
slug: 238-design-twitter
level: System Design & DSU
difficulty: Medium
patterns: [design, heap, k-way-merge]
link: https://leetcode.com/problems/design-twitter/
---

## Problem

Design a simplified Twitter with:

- `postTweet(userId, tweetId)`: the user posts a new tweet (tweet ids are unique).
- `getNewsFeed(userId)`: return the **10 most recent** tweet ids posted by the user or anyone they follow, newest first.
- `follow(followerId, followeeId)`: start following.
- `unfollow(followerId, followeeId)`: stop following.

## Example

```text
Input:
  postTweet(1, 5)
  getNewsFeed(1)      -> [5]
  follow(1, 2)
  postTweet(2, 6)
  getNewsFeed(1)      -> [6, 5]
  unfollow(1, 2)
  getNewsFeed(1)      -> [5]
```

## Approach

**Intuition:** Each user's own tweets are already sorted by time if we append them with a global, increasing `timestamp`. A news feed is the **top 10 of several sorted lists**, which is a classic **k-way merge** with a max-heap. Seed the heap with each followed user's newest tweet. Every time we pop one, push the next-older tweet from the same user. We stop after 10 pops, so the cost depends on the number of followees, not on the number of tweets.

Brute force: collect every tweet of the user and their followees, sort, and take 10. That is O(T log T) per feed.

1. State: `time` counter, `unordered_map<int, vector<pair<int,int>>> tweets` (user → list of `(time, tweetId)`), `unordered_map<int, unordered_set<int>> following`.
2. `postTweet`: append `(time++, tweetId)` to `tweets[userId]`.
3. `follow` / `unfollow`: insert or erase in `following[follower]`. Ignore self-follow and self-unfollow.
4. `getNewsFeed(u)`: the candidate users are `{u} ∪ following[u]`. For each user with tweets, push `(time, tweetId, user, index)` of their last tweet into a max-heap. Pop up to 10 times, and after each pop push that user's previous tweet (`index − 1`) if there is one.

## Dry Run

| Op | tweets | following[1] | Heap seeds | Feed |
|----|--------|--------------|------------|------|
| post(1,5) | 1: [(0,5)] | {} | – | – |
| feed(1) | | {} | (0,5) | [5] |
| follow(1,2) | | {2} | – | – |
| post(2,6) | 2: [(1,6)] | {2} | – | – |
| feed(1) | | {2} | (0,5), (1,6) | pop 6, pop 5 → [6,5] |
| unfollow(1,2) | | {} | – | – |
| feed(1) | | {} | (0,5) | [5] |

## Complexity

- **Time:** `postTweet`, `follow` and `unfollow` are O(1) average (hash ops). `getNewsFeed` is O(F + 10·log F), where F is the number of followees, because it seeds F entries and then does at most 10 pops and pushes.
- **Space:** O(U + T + E) for users, tweets and follow edges.

## Edge Cases

- A user follows themselves: do not double-count their tweets (always add self separately and ignore self-follow).
- Unfollowing someone you never followed does nothing.
- The feed for a user with no tweets and no followees is empty.
- Fewer than 10 tweets in total: return what exists.

## Tips & Tricks

- "Top-k most recent from many sorted streams" is a k-way merge with a heap, just like *Merge k Sorted Lists*.
- A **global timestamp** gives a total order across users. Do not rely on tweet ids being increasing.
- Store tweets per user (pull model). It keeps posting O(1). Fan-out on write (push model) is the real-world alternative for read-heavy feeds.
- Common mistake: pushing every tweet of every followee into the heap. Push only one per user, then advance.

## Interview Follow-ups

- Delete a tweet (mark it as removed, or keep a linked list per user).
- Scale to millions of users: compare push vs pull fan-out, and handle celebrities with a hybrid approach.
- Paginate the feed (`getNewsFeed(userId, before = timestamp)`).
- Rank by likes or engagement instead of time.
