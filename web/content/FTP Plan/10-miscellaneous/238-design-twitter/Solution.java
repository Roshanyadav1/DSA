// #238 Design Twitter
// Approach: Per-user tweet lists stamped with a global time, plus a follow set per user.
//           News feed = k-way merge: max-heap seeded with each candidate user's newest tweet;
//           pop 10 times, each time pushing that user's next-older tweet.
// Time    : post/follow/unfollow O(1) avg; getNewsFeed O(F + 10 log F), F = followees
// Space   : O(users + tweets + follow edges)
import java.util.ArrayList;
import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.PriorityQueue;
import java.util.Set;

public class Solution {
    static class Twitter {
        private int time = 0;                                                  // global, increasing timestamp
        private final Map<Integer, List<int[]>> tweets = new HashMap<>();      // user -> [{time, tweetId}]
        private final Map<Integer, Set<Integer>> following = new HashMap<>();  // user -> followees

        public void postTweet(int userId, int tweetId) {
            tweets.computeIfAbsent(userId, k -> new ArrayList<>()).add(new int[]{time++, tweetId});
        }

        public List<Integer> getNewsFeed(int userId) {
            // heap entry: {time, tweetId, user, index in that user's list}; newest time first
            PriorityQueue<int[]> pq = new PriorityQueue<>((a, b) -> Integer.compare(b[0], a[0]));
            seed(pq, userId);
            for (int f : following.computeIfAbsent(userId, k -> new HashSet<>())) seed(pq, f);

            List<Integer> feed = new ArrayList<>();
            while (!pq.isEmpty() && feed.size() < 10) {
                int[] top = pq.poll();
                feed.add(top[1]);
                int u = top[2], i = top[3];
                if (i > 0) {                                   // advance to u's older tweet
                    int[] prev = tweets.get(u).get(i - 1);
                    pq.add(new int[]{prev[0], prev[1], u, i - 1});
                }
            }
            return feed;
        }

        private void seed(PriorityQueue<int[]> pq, int u) {
            List<int[]> list = tweets.get(u);
            if (list != null && !list.isEmpty()) {
                int i = list.size() - 1;                       // newest tweet of u
                pq.add(new int[]{list.get(i)[0], list.get(i)[1], u, i});
            }
        }

        public void follow(int followerId, int followeeId) {
            if (followerId != followeeId)                      // self added anyway
                following.computeIfAbsent(followerId, k -> new HashSet<>()).add(followeeId);
        }

        public void unfollow(int followerId, int followeeId) {
            following.computeIfAbsent(followerId, k -> new HashSet<>()).remove(followeeId);
        }
    }

    static String show(List<Integer> v) {
        StringBuilder s = new StringBuilder("[");
        for (int i = 0; i < v.size(); i++) s.append(i > 0 ? "," : "").append(v.get(i));
        return s.append("]").toString();
    }

    public static void main(String[] args) {
        Twitter tw = new Twitter();
        tw.postTweet(1, 5);
        System.out.println("feed(1): expected [5]   vs got " + show(tw.getNewsFeed(1)));
        tw.follow(1, 2);
        tw.postTweet(2, 6);
        System.out.println("feed(1): expected [6,5] vs got " + show(tw.getNewsFeed(1)));
        tw.unfollow(1, 2);
        System.out.println("feed(1): expected [5]   vs got " + show(tw.getNewsFeed(1)));

        // more than 10 tweets -> only the 10 newest
        Twitter t2 = new Twitter();
        for (int i = 1; i <= 12; i++) t2.postTweet(i % 2 != 0 ? 1 : 3, i);   // odd ids by 1, even by 3
        t2.follow(1, 3);
        System.out.println("feed(1): expected [12,11,10,9,8,7,6,5,4,3] vs got " + show(t2.getNewsFeed(1)));
    }
}
