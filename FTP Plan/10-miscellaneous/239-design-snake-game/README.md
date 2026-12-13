---
title: "Design Snake Game"
number: 239
slug: 239-design-snake-game
level: System Design & DSU
difficulty: Medium
patterns: [design, deque, hashing]
link: https://leetcode.com/problems/design-snake-game/
---

## Problem

Design the classic Snake game on a `height × width` grid. The snake starts at `(0,0)` with length 1. `food` is a list of `(row, col)` positions that appear **one at a time**, in order. The next one appears only after the current one is eaten.

`move(direction)` with `direction ∈ {"U","D","L","R"}` moves the head one cell and returns the **score** (the number of food items eaten), or `-1` if the game is over. The game ends when the head leaves the grid or runs into the snake's body. Eating food makes the snake grow by 1, because the tail does not move on that step.

## Example

```text
Input:  width = 3, height = 2, food = [[1,2],[0,1]]
        move("R") -> 0
        move("D") -> 0
        move("R") -> 1   (eats food at (1,2), snake length 2)
        move("U") -> 1
        move("L") -> 2   (eats food at (0,1), snake length 3)
        move("U") -> -1  (head leaves the grid)
```

## Approach

**Intuition:** A snake move changes only the two **ends** of the body: a new head is added, and the tail is removed unless the snake eats. A `deque` of cells models that exactly, with O(1) at both ends. Checking "did the head hit the body?" needs fast membership, so we also keep a **hash set** of occupied cells. The subtle part is that the tail leaves its cell **before** the head arrives, so the head may legally move into the cell the tail just left.

Brute force: store the body in a vector and scan it on every move for collisions, at O(length) per move.

1. State: `deque<pair<int,int>> body` (front = head), `unordered_set<int> occupied` (cell encoded as `r * width + c`), `foodIdx`, `score`.
2. `move(dir)`: compute the new head `(r, c)`. If it is out of bounds, return `-1`.
3. If the new head is the current food, increment `score` and `foodIdx` and keep the tail (the snake grows).
4. Otherwise pop the tail from `body` and erase it from `occupied`.
5. If the new head is in `occupied`, it is a self-collision: return `-1`.
6. Push the head to the front, insert it into `occupied`, and return `score`.

## Dry Run

| Move | New head | Food? | Body after (head first) | Score |
|------|----------|-------|-------------------------|-------|
| R | (0,1) | no | (0,1) | 0 |
| D | (1,1) | no | (1,1) | 0 |
| R | (1,2) | yes | (1,2) (1,1) | 1 |
| U | (0,2) | no | (0,2) (1,2) | 1 |
| L | (0,1) | yes | (0,1) (0,2) (1,2) | 2 |
| U | (-1,1) | out | – | -1 |

## Complexity

- **Time:** O(1) average per move, from deque push/pop plus hash insert/erase/lookup.
- **Space:** O(snake length + food count).

## Edge Cases

- The head moves into the cell the tail is just leaving. This is **legal**, which is why the tail is removed before the collision check.
- Food that appears on the snake's body (LeetCode guarantees it does not, but be careful).
- No more food left: just move.
- Calling `move` after game over: either keep returning `-1` or treat it as undefined (we latch `-1`).

## Tips & Tricks

- "Body that grows at the head and shrinks at the tail" means a **deque**. "Fast collision check" means a **hash set**.
- Encode a cell as `r * width + c` to use a plain `unordered_set<int>`.
- Order of operations: bounds check, then eat-or-pop-tail, then self-collision check, then push the head.
- Common mistake: checking collision *before* removing the tail, which falsely kills the snake when it chases its own tail.

## Interview Follow-ups

- Multiple food items visible at once (store them in a set).
- Obstacles on the board, or wrap-around edges (torus).
- Two snakes or multiplayer: collisions between snakes.
- Render the board: what would you change to support an O(1) "what is at cell (r,c)" query?
