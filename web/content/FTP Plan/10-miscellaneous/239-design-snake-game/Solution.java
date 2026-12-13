// #239 Design Snake Game
// Approach: deque of body cells (front = head) + hash set of occupied cells.
//           move: bounds check -> eat (keep tail) or pop tail -> self-collision check -> push head.
//           The tail is removed BEFORE the collision check because the head may enter its old cell.
// Time    : O(1) average per move
// Space   : O(snake length + food)
import java.util.ArrayDeque;
import java.util.Deque;
import java.util.HashSet;
import java.util.Set;

public class Solution {
    static class SnakeGame {
        private final int W, H;
        private int score = 0, foodIdx = 0;
        private boolean over = false;
        private final int[][] food;
        private final Deque<int[]> body = new ArrayDeque<>();   // first = head, {row, col}
        private final Set<Integer> occupied = new HashSet<>();  // cell id = r * W + c

        SnakeGame(int width, int height, int[][] food) {
            this.W = width;
            this.H = height;
            this.food = food;
            body.addFirst(new int[]{0, 0});
            occupied.add(0);
        }

        public int move(String dir) {
            if (over) return -1;                 // latch game over
            int[] head = body.peekFirst();
            int r = head[0], c = head[1];
            switch (dir) {
                case "U": r--; break;
                case "D": r++; break;
                case "L": c--; break;
                default:  c++; break;            // "R"
            }

            if (r < 0 || r >= H || c < 0 || c >= W) { over = true; return -1; }   // hit the wall

            boolean eats = foodIdx < food.length && food[foodIdx][0] == r && food[foodIdx][1] == c;
            if (eats) {
                score++;
                foodIdx++;                       // grow: tail stays
            } else {
                int[] tail = body.pollLast();    // tail leaves first ...
                occupied.remove(tail[0] * W + tail[1]);
            }
            if (occupied.contains(r * W + c)) { over = true; return -1; }   // ... then check self-bite
            body.addFirst(new int[]{r, c});
            occupied.add(r * W + c);
            return score;
        }
    }

    public static void main(String[] args) {
        SnakeGame g = new SnakeGame(3, 2, new int[][]{{1, 2}, {0, 1}});
        String[] dirs = {"R", "D", "R", "U", "L", "U"};
        int[] exps = {0, 0, 1, 1, 2, -1};
        for (int i = 0; i < dirs.length; i++)
            System.out.println("move(" + dirs[i] + "): expected " + exps[i] + " vs got " + g.move(dirs[i]));

        // Head may enter the cell the tail is leaving in the same step (legal)
        SnakeGame g2 = new SnakeGame(2, 2, new int[][]{{0, 1}, {1, 1}});
        g2.move("R"); g2.move("D"); g2.move("L");        // length 3, body (1,0) (1,1) (0,1)
        System.out.println("tail chase U: expected 2  vs got " + g2.move("U"));

        // Real self-collision: length-5 snake turns into its own body
        SnakeGame g3 = new SnakeGame(3, 3, new int[][]{{0, 1}, {0, 2}, {1, 2}, {1, 1}});
        g3.move("R"); g3.move("R"); g3.move("D"); g3.move("L");   // eats all 4 -> length 5
        System.out.println("self bite U:  expected -1 vs got " + g3.move("U"));
    }
}
