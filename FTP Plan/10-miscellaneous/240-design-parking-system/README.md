---
title: "Design Parking System"
number: 240
slug: 240-design-parking-system
level: System Design & DSU
difficulty: Easy
patterns: [design, counting]
link: https://leetcode.com/problems/design-parking-system/
---

## Problem

Design a parking lot with three kinds of slots: **big**, **medium** and **small**, with a fixed number of each.

- `ParkingSystem(big, medium, small)`: create the lot with those slot counts.
- `addCar(carType)`: `carType` is `1` (big), `2` (medium) or `3` (small). A car can only park in a slot of **its own type**. Return `true` and occupy a slot if one is free, otherwise return `false`.

(Extension implemented in the solution: `removeCar(carType)` frees a slot when a car leaves.)

## Example

```text
Input:
  ParkingSystem(1, 1, 0)
  addCar(1) -> true    (big slot taken)
  addCar(2) -> true    (medium slot taken)
  addCar(3) -> false   (there are no small slots)
  addCar(1) -> false   (the only big slot is already used)
```

## Approach

**Intuition:** The lot does not care *which* slot a car takes, only *how many* are free of each type. So the whole state is **three counters**. `carType` is already 1, 2 or 3, so it can index directly into an array of counts. Each operation is then a single array access.

1. Store `free[4]`, with `free[1] = big`, `free[2] = medium`, `free[3] = small` (index 0 unused).
2. `addCar(t)`: if `free[t] == 0`, return `false`. Otherwise decrement it and return `true`.
3. `removeCar(t)` (extension): if `free[t] < capacity[t]`, increment it.

## Dry Run

Start with `free = [_, 1, 1, 0]`.

| Call | free before | Result | free after |
|------|-------------|--------|-----------|
| addCar(1) | [1,1,0] | true | [0,1,0] |
| addCar(2) | [0,1,0] | true | [0,0,0] |
| addCar(3) | [0,0,0] | false | [0,0,0] |
| addCar(1) | [0,0,0] | false | [0,0,0] |

## Complexity

- **Time:** O(1) per operation, since each is one array lookup and update.
- **Space:** O(1), using three counters.

## Edge Cases

- A capacity of `0` for a type means every `addCar` of that type fails.
- Invalid `carType` (outside 1–3): validate it in a real system.
- `removeCar` on an empty lot must not push a counter above its capacity.
- Very large capacities are fine because we store counts, not slots.

## Tips & Tricks

- Ask yourself whether the identity of each slot matters. If not, **count**, don't store.
- Using the input value as an array index (`free[carType]`) removes `if/else` chains.
- This is the warm-up version of a real low-level design (LLD) interview question. Be ready to grow it into classes (`Vehicle`, `Slot`, `Level`, `Ticket`).
- Common mistake: over-engineering with maps or lists for an O(1) counter problem.

## Interview Follow-ups

- Smaller cars may use bigger slots (a small car takes medium or big if small is full). Greedily try the smallest fitting slot first.
- Return a **slot id** and support `leave(slotId)`: keep a min-heap or free-list per type to hand out the nearest slot.
- Multiple levels, entry/exit gates, tickets and fees: a full object-oriented LLD.
- Concurrency: two gates at once need atomic counters or locks.
