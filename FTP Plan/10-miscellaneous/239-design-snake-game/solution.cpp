// #239 Design Snake Game
// Approach: deque of body cells (front = head) + hash set of occupied cells.
//           move: bounds check -> eat (keep tail) or pop tail -> self-collision check -> push head.
//           The tail is removed BEFORE the collision check because the head may enter its old cell.
// Time    : O(1) average per move
// Space   : O(snake length + food)
#include <bits/stdc++.h>
using namespace std;

class SnakeGame {
    int W, H, score = 0;
    size_t foodIdx = 0;
    bool over = false;
    vector<vector<int>> food;
    deque<pair<int, int>> body;              // front = head
    unordered_set<int> occupied;             // cell id = r * W + c

public:
    SnakeGame(int width, int height, vector<vector<int>> f) : W(width), H(height), food(std::move(f)) {
        body.push_back({0, 0});
        occupied.insert(0);
    }

    int move(const string& dir) {
        if (over) return -1;                 // latch game over
        auto [r, c] = body.front();
        if (dir == "U") r--;
        else if (dir == "D") r++;
        else if (dir == "L") c--;
        else c++;                            // "R"

        if (r < 0 || r >= H || c < 0 || c >= W) { over = true; return -1; }   // hit the wall

        bool eats = foodIdx < food.size() && food[foodIdx][0] == r && food[foodIdx][1] == c;
        if (eats) {
            score++;
            foodIdx++;                       // grow: tail stays
        } else {
            auto tail = body.back();         // tail leaves first ...
            body.pop_back();
            occupied.erase(tail.first * W + tail.second);
        }
        if (occupied.count(r * W + c)) { over = true; return -1; }   // ... then check self-bite
        body.push_front({r, c});
        occupied.insert(r * W + c);
        return score;
    }
};

int main() {
    SnakeGame g(3, 2, {{1, 2}, {0, 1}});
    vector<pair<string, int>> steps = {{"R", 0}, {"D", 0}, {"R", 1}, {"U", 1}, {"L", 2}, {"U", -1}};
    for (auto& [d, exp] : steps)
        cout << "move(" << d << "): expected " << exp << " vs got " << g.move(d) << "\n";

    // Head may enter the cell the tail is leaving in the same step (legal)
    SnakeGame g2(2, 2, {{0, 1}, {1, 1}});
    g2.move("R"); g2.move("D"); g2.move("L");        // length 3, body (1,0) (1,1) (0,1)
    cout << "tail chase U: expected 2  vs got " << g2.move("U") << "\n";

    // Real self-collision: length-5 snake turns into its own body
    SnakeGame g3(3, 3, {{0, 1}, {0, 2}, {1, 2}, {1, 1}});
    g3.move("R"); g3.move("R"); g3.move("D"); g3.move("L");   // eats all 4 -> length 5
    cout << "self bite U:  expected -1 vs got " << g3.move("U") << "\n";
    return 0;
}
